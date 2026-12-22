/*! @file client_main.cpp
Параметры запуска и точка входа приложения-клиента. */

#include <charconv>
#include <csignal>
#include <iostream>
#include <stdexcept>
#include <string>
#include <string_view>
#include <unistd.h>

#include "client/client.hpp"


int main(int argc, char** argv) {
    std::string host = "localhost";
    unsigned short port = 4040;
    unsigned requests = 0;

    try {
        int option;
        while ((option = getopt(argc, argv, "h:p:n:")) != -1) {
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
            case 'n': {
                const std::string_view value(optarg);
                const char* end = value.data() + value.size();
                const auto parsed = std::from_chars(value.data(), end, requests);
                if (parsed.ec != std::errc{} || parsed.ptr != end || requests == 0) {
                    throw std::invalid_argument("Request count must be a positive integer");
                }
                break;
            }
            default:
                throw std::invalid_argument("Invalid option");
            }
        }
        if (optind != argc || host.empty()) {
            throw std::invalid_argument("Usage: rps-client [-h host] [-p port] [-n requests]");
        }
        if (std::signal(SIGPIPE, SIG_IGN) == SIG_ERR) {
            throw std::runtime_error("Cannot ignore SIGPIPE");
        }
        rps::runClient(host, port, requests);
    } catch (const std::exception& error) {
        std::cerr << "Client error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
