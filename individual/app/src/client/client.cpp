/*! @file client.cpp
Обмен запросами с сервером и вывод результатов игры. */

#include "client/client.hpp"

#include <cerrno>
#include <cstdint>
#include <iostream>
#include <netdb.h>
#include <netinet/in.h>
#include <sstream>
#include <stdexcept>
#include <sys/socket.h>
#include <system_error>
#include <unistd.h>


namespace rps {
namespace {

constexpr std::size_t maxResponseSize = 256;

int connectToServer(const std::string& host, unsigned short port) {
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

    const int fd = socket(AF_INET, SOCK_STREAM, 0);
    if (fd == -1) {
        throw std::system_error(errno, std::generic_category(), "socket");
    }
    if (connect(fd, reinterpret_cast<const sockaddr*>(&address), sizeof(address)) == -1) {
        const int error = errno;
        close(fd);
        throw std::system_error(error, std::generic_category(), "connect");
    }
    return fd;
}

std::string sendRequest(int fd, std::string command) {
    command += '\n';
    std::size_t sent = 0;
    while (sent < command.size()) {
        const ssize_t count = send(fd, command.data() + sent, command.size() - sent, 0);
        if (count < 0 && errno == EINTR) {
            continue;
        }
        if (count < 0) {
            throw std::system_error(errno, std::generic_category(), "send");
        }
        if (count == 0) {
            throw std::runtime_error("Server connection closed");
        }
        sent += static_cast<std::size_t>(count);
    }

    std::string reply;
    char buffer[maxResponseSize];
    while (true) {
        const ssize_t count = recv(fd, buffer, sizeof(buffer), 0);
        if (count < 0 && errno == EINTR) {
            continue;
        }
        if (count < 0) {
            throw std::system_error(errno, std::generic_category(), "recv");
        }
        if (count == 0) {
            throw std::runtime_error("Server connection closed");
        }
        reply.append(buffer, static_cast<std::size_t>(count));
        const auto newline = reply.find('\n');
        if (newline != std::string::npos && newline == reply.size() - 1 && newline <= maxResponseSize) {
            reply.pop_back();
            return reply;
        }
        if (newline != std::string::npos || reply.size() > maxResponseSize) {
            throw std::runtime_error("Invalid response from server");
        }
    }
}

void printScore(const char* label, std::istringstream& reply) {
    std::uint64_t wins, losses, draws;
    std::string extra;
    if (!(reply >> wins >> losses >> draws) || (reply >> extra)) {
        throw std::runtime_error("Invalid score from server");
    }
    std::cout << label << ": " << wins << " wins, " << losses << " losses, " << draws << " draws\n";
}

bool enterName(int fd) {
    std::string player;
    while (std::cout << "Name: " && std::getline(std::cin, player)) {
        if (player.empty() || player.size() > 64) {
            std::cout << "Enter a name between 1 and 64 bytes.\n";
            continue;
        }
        const std::string response = sendRequest(fd, "name " + player);
        if (response == "ERROR invalid_name") {
            std::cout << "Use a name without leading or trailing spaces or control characters.\n";
            continue;
        }
        std::istringstream reply(response);
        std::string type;
        if (!(reply >> type) || type != "READY") {
            throw std::runtime_error("Unexpected response to name");
        }
        printScore("All-time stats", reply);
        return true;
    }
    return false;
}

void play(int fd) {
    if (!enterName(fd)) {
        return;
    }
    std::cout << "Commands: rock, paper, scissors, stats, surrender, start, quit\n"
        << "New session. Session score: 0 wins, 0 losses, 0 draws\n";
    std::size_t round = 0;
    std::string command;
    while (std::cout << "> " && std::getline(std::cin, command)) {
        if (command == "quit") {
            return;
        }
        if (command != "rock" && command != "paper" && command != "scissors" &&
            command != "stats" && command != "surrender" && command != "start") {
            std::cout << "Enter rock, paper, scissors, stats, surrender, start or quit.\n";
            continue;
        }

        std::istringstream reply(sendRequest(fd, command));
        std::string type;
        reply >> type;
        if (type == "ROUND") {
            std::string player, computer, result;
            if (!(reply >> player >> computer >> result)) {
                throw std::runtime_error("Invalid round from server");
            }
            std::cout << "Round " << ++round << ": you played " << player << ", computer played "
                << computer << " (" << result << ")\n";
            printScore("Session score", reply);
        } else if (type == "STATS") {
            printScore("All-time stats", reply);
        } else if (type == "SUMMARY") {
            printScore("Session summary", reply);
            std::cout << "Enter start to play again.\n";
        } else if (type == "STARTED") {
            round = 0;
            std::cout << "New session. ";
            printScore("Session score", reply);
        } else if (type == "ERROR") {
            std::string reason;
            reply >> reason;
            std::cout << "Error: " << reason << '\n';
        } else {
            throw std::runtime_error("Unexpected response from server");
        }
    }
}

} // namespace

void runClient(const std::string& host, unsigned short port) {
    const int fd = connectToServer(host, port);
    try {
        play(fd);
    } catch (...) {
        close(fd);
        throw;
    }
    close(fd);
}

} // namespace rps
