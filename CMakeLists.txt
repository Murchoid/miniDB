cmake_minimum_required(VERSION 3.16)

project(miniDb VERSION 0.1 LANGUAGES C)

# Sources
set(SOURCES
    ${CMAKE_CURRENT_SOURCE_DIR}/main.c
    ${CMAKE_CURRENT_SOURCE_DIR}/parser/parser.c
    ${CMAKE_CURRENT_SOURCE_DIR}/sb/sb.c
    ${CMAKE_CURRENT_SOURCE_DIR}/sb/xxH64.c
    ${CMAKE_CURRENT_SOURCE_DIR}/miniDb/miniDb.c
    ${CMAKE_CURRENT_SOURCE_DIR}/tokenizer/tokenizer.c
)

add_executable(miniDb ${SOURCES})

target_include_directories(miniDb PRIVATE
	${CMAKE_CURRENT_SOURCE_DIR}
	${CMAKE_CURRENT_SOURCE_DIR}/parser
	${CMAKE_CURRENT_SOURCE_DIR}/sb
	${CMAKE_CURRENT_SOURCE_DIR}/miniDb
	${CMAKE_CURRENT_SOURCE_DIR}/tokenizer
)