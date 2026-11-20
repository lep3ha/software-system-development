cmake_minimum_required(VERSION 3.10)
project(sphere_motion LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 14)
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

find_package(Threads REQUIRED)
target_link_libraries(${PROJECT_NAME} PRIVATE Threads::Threads)

include(CTest)
if(BUILD_TESTING)
  add_executable(sphere_physics_tests
    tests/sphere_physics_tests.cpp
    src/model/sphere_physics.cpp
  )
  add_test(NAME sphere_physics COMMAND sphere_physics_tests)
endif()
