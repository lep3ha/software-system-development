/*! @file game_server.cpp
Приём подключений и обмен сообщениями в общем цикле poll. */

#include "server/game_server.hpp"

#include <cerrno>
#include <chrono>
#include <fcntl.h>
#include <iostream>
#include <map>
#include <netdb.h>
#include <netinet/in.h>
#include <poll.h>
#include <stdexcept>
#include <sys/socket.h>
#include <system_error>
#include <unistd.h>
#include <vector>

#include "server/game_protocol.hpp"


namespace rps {
namespace {

/// Прекращаем чтение у клиента, пока он не заберёт накопившиеся ответы.
constexpr std::size_t maxPendingOutput = 64 * 1024;
using Clock = std::chrono::steady_clock;

struct Connection {
    GameSession session;
    std::string input;  ///< Незавершённый запрос.
    std::string output; ///< Ответы, которые ещё предстоит отправить.
    bool closing = false;
};

using Connections = std::map<int, Connection>;

bool canRead(const Connection& connection) {
    return !connection.closing && connection.output.size() < maxPendingOutput;
}

std::system_error socketError(const char* operation) {
    return std::system_error(errno, std::generic_category(), operation);
}

bool retrySocketOperation() {
    return errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR;
}

bool setNonBlocking(int fd) {
    const int flags = fcntl(fd, F_GETFL);
    return flags != -1 && fcntl(fd, F_SETFL, flags | O_NONBLOCK) != -1;
}

int listenOn(const std::string& host, unsigned short port) {
    addrinfo hints{};
    hints.ai_family = AF_INET;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_NUMERICSERV;
    addrinfo* resolved = nullptr;
    const int result = getaddrinfo(host.c_str(), std::to_string(port).c_str(), &hints, &resolved);
    if (result != 0) {
        throw std::runtime_error(std::string("getaddrinfo: ") + gai_strerror(result));
    }
    const auto address = *reinterpret_cast<const sockaddr_in*>(resolved->ai_addr);
    freeaddrinfo(resolved);

    const int listener = socket(AF_INET, SOCK_STREAM, 0);
    if (listener == -1) {
        throw socketError("socket");
    }
    try {
        const int enabled = 1;
        if (setsockopt(listener, SOL_SOCKET, SO_REUSEADDR, &enabled, sizeof(enabled)) == -1) {
            throw socketError("setsockopt");
        }
        if (!setNonBlocking(listener)) {
            throw socketError("fcntl");
        }
        if (bind(listener, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) == -1) {
            throw socketError("bind");
        }
        if (listen(listener, SOMAXCONN) == -1) {
            throw socketError("listen");
        }
    } catch (...) {
        close(listener);
        throw;
    }
    return listener;
}

// Возвращает false при исчерпании дескрипторов. Уже принятые клиенты продолжают работать.
bool acceptConnection(int listener, Connections& connections) {
    const int fd = accept(listener, nullptr, nullptr);
    if (fd == -1) {
        if (errno == EMFILE || errno == ENFILE) {
            return false;
        }
        if (!retrySocketOperation() && errno != ECONNABORTED && errno != EPROTO) {
            throw socketError("accept");
        }
        return true;
    }
    if (!setNonBlocking(fd)) {
        const int error = errno;
        close(fd);
        std::cerr << "fcntl: " << std::generic_category().message(error) << '\n';
        return true;
    }
    try {
        connections.try_emplace(fd);
    } catch (...) {
        close(fd);
        throw;
    }
    return true;
}

bool readConnection(int fd, Connection& connection, GameProtocol& game) {
    char buffer[4096];
    const ssize_t size = recv(fd, buffer, sizeof(buffer), 0);
    if (size == -1) {
        return retrySocketOperation();
    }
    if (size == 0) {
        connection.closing = true;
        return true;
    }

    connection.input.append(buffer, static_cast<std::size_t>(size));
    std::size_t start = 0;
    while (true) {
        const std::size_t newline = connection.input.find('\n', start);
        const std::size_t end = newline == std::string::npos ? connection.input.size() : newline;
        if (end - start > maxMessageSize) {
            connection.output += "ERROR message_too_long\n";
            connection.closing = true;
            connection.input.clear();
            return true;
        }
        if (newline == std::string::npos) {
            connection.input.erase(0, start);
            return true;
        }
        const auto request = std::string_view(connection.input).substr(start, end - start);
        connection.output += game.request(connection.session, request);
        connection.output += '\n';
        start = newline + 1;
    }
}

bool writeConnection(int fd, Connection& connection) {
    const ssize_t size = send(fd, connection.output.data(), connection.output.size(), 0);
    if (size == -1) {
        return retrySocketOperation();
    }
    connection.output.erase(0, static_cast<std::size_t>(size));
    return true;
}

bool serviceConnection(const pollfd& descriptor, Connection& connection, GameProtocol& game) {
    const short ready = descriptor.revents;
    if (ready & (POLLERR | POLLNVAL)) {
        return false;
    }
    if ((ready & (POLLOUT | POLLHUP)) && !connection.output.empty() &&
        !writeConnection(descriptor.fd, connection)) {
        return false;
    }
    if ((ready & (POLLIN | POLLHUP)) && canRead(connection) &&
        !readConnection(descriptor.fd, connection, game)) {
        return false;
    }
    return !connection.closing || !connection.output.empty();
}

void pollConnections(int listener, Connections& connections, GameProtocol& game) {
    std::vector<pollfd> descriptors;
    Clock::time_point nextAccept{};

    while (true) {
        descriptors.clear();
        const bool accepting = Clock::now() >= nextAccept;
        descriptors.push_back({accepting ? listener : -1, POLLIN, 0});
        for (const auto& [fd, connection] : connections) {
            short events = connection.output.empty() ? 0 : POLLOUT;
            if (canRead(connection)) {
                events |= POLLIN;
            }
            descriptors.push_back({fd, events, 0});
        }
        if (poll(descriptors.data(), descriptors.size(), accepting ? -1 : 100) == -1) {
            if (errno == EINTR) {
                continue;
            }
            throw socketError("poll");
        }
        for (std::size_t index = 1; index < descriptors.size(); ++index) {
            const pollfd& descriptor = descriptors[index];
            const int fd = descriptor.fd;
            if (descriptor.revents && !serviceConnection(descriptor, connections.at(fd), game)) {
                close(fd);
                connections.erase(fd);
            }
        }
        const short listenerEvents = descriptors.front().revents;
        if (listenerEvents & (POLLERR | POLLHUP | POLLNVAL)) {
            throw std::runtime_error("Listening socket is unavailable");
        }
        if ((listenerEvents & POLLIN) && !acceptConnection(listener, connections)) {
            nextAccept = Clock::now() + std::chrono::milliseconds(100);
        }
    }
}

} // namespace

void runServer(const std::string& host, unsigned short port, const std::string& statisticsPath) {
    GameProtocol game(statisticsPath);
    Connections connections;
    const int listener = listenOn(host, port);
    try {
        std::cout << "Listening on " << host << ':' << port << std::endl;
        pollConnections(listener, connections, game);
    } catch (...) {
        for (const auto& entry : connections) {
            close(entry.first);
        }
        close(listener);
        throw;
    }
}

} // namespace rps
