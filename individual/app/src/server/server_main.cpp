/*! @file server_main.cpp
Параметры запуска и точка входа приложения-сервера. */

#include <charconv>
#include <csignal>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unistd.h>

#include "server/game_server.hpp"


int main(int argc, char** argv) {
    std::string host = "localhost";
    unsigned short port = 4040;
    std::string statisticsPath = "statistics.tsv";

    try {
        int option;
        while ((option = getopt(argc, argv, "h:p:s:")) != -1) {
            switch (option) {
            case 'h':
                host = optarg;
                break;
            case 'p': {
                const std::string_view value(optarg);
                const char* end = value.data() + value.size();
                const auto parsed = std::from_chars(value.data(), end, port);
                if (parsed.ec != std::errc{} || parsed.ptr != end || port == 0) {
                    throw std::invalid_argument("Port must be between 1 and 65535");
                }
                break;
            }
            case 's':
                statisticsPath = optarg;
                break;
            default:
                throw std::invalid_argument("Invalid option");
            }
        }
        if (optind != argc || host.empty() || statisticsPath.empty()) {
            throw std::invalid_argument("Usage: rps-server [-h host] [-p port] [-s statistics_file]");
        }
        // Разрыв соединения при отправке должен завершить обслуживание только этого клиента.
        if (std::signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
            throw std::runtime_error("Cannot ignore SIGPIPE");
        }
        rps::runServer(host, port, statisticsPath);
    } catch (const std::exception& error) {
        std::cerr << "Server error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
