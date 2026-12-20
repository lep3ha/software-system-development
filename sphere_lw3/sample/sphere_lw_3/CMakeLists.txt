cmake_minimum_required(VERSION 3.10)
project(sphere_motion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")

## Пути поиска заголовочных файлов.
include_directories(
  src
)
## Исполняемый файл.
add_executable(${PROJECT_NAME}
  src/model/sphere_physics.cpp
  src/view/console_io.cpp
  src/controller/sphere_motion.cpp
  src/sphere_motion_main.cpp
)
