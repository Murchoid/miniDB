cmake_minimum_required(VERSION 3.15)
project(MiniDB VERSION 0.0.1 LANGUAGES C)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)

set(SOURCES
    src/main.c
)

set(HEADERS
    include/Include.h
    ./src/common/helpers.h
)

add_executable(minidb ${SOURCES} ${HEADERS})

target_include_directories(minidb PRIVATE include)