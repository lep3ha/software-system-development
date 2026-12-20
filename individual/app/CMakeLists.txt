cmake_minimum_required(VERSION 3.10)
project(rock_paper_scissors LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

## Исполняемый файл сервера.
add_executable(rps-server
    src/model/game.cpp
    src/server/game_protocol.cpp
    src/server/game_server.cpp
    src/server/server_main.cpp
    src/server/statistics_storage.cpp
)
target_include_directories(rps-server PRIVATE src)
target_compile_options(rps-server PRIVATE -Wall -Wextra)

## Исполняемый файл клиента.
add_executable(rps-client
    src/client/client.cpp
    src/client/client_main.cpp
)
target_include_directories(rps-client PRIVATE src)
target_compile_options(rps-client PRIVATE -Wall -Wextra)
