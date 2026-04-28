cmake_minimum_required(VERSION 3.16)

project(miniDb VERSION 0.1 LANGUAGES C)

# Sources
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/miniDb.c
)

add_executable(miniDb ${SOURCES})
