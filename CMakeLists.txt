cmake_minimum_required(VERSION 3.10)
project(cpp-data-logger VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
if(MSVC)
    add_compile_definitions(_CRT_SECURE_NO_WARNINGS)
endif()

include_directories(include)

add_executable(main
    src/main.cpp
    src/queue.cpp
    src/tick.cpp
    src/utils.cpp
    src/writer.cpp
)
