cmake_minimum_required(VERSION 3.20)
project(CHESS CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

find_package(SFML 3 COMPONENTS Graphics Window System REQUIRED)

add_executable(chess src/main.cpp src/board.cpp src/renderer.cpp src/move_generator.cpp src/game.cpp)

target_include_directories(chess PRIVATE include)

target_link_libraries(chess
    SFML::Graphics
    SFML::Window
    SFML::System
)

target_link_options(chess PRIVATE -mconsole)