cmake_minimum_required(VERSION 3.10)
project(cpp-data-logger VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include_directories(include)

add_executable(main
    src/main.cpp
    src/tick.cpp   # <-- make sure Tick.cpp is included
    src/utils.cpp
    src/writer.cpp
)
