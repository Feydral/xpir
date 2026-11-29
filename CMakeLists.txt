cmake_minimum_required(VERSION 3.20)

project(xpir
    VERSION 1.0.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 17)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB_RECURSE XPIR_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(xpir STATIC ${XPIR_SOURCES})
add_library(xpir::xpir ALIAS xpir)

target_include_directories(xpir
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
    PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/src
)

if(MSVC)
    target_compile_options(xpir PRIVATE /W4)
else()
    target_compile_options(xpir PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(example example/main.c)
target_link_libraries(example PRIVATE xpir::xpir)

if(MSVC)
    target_compile_options(example PRIVATE /W4)
else()
    target_compile_options(example PRIVATE -Wall -Wextra -Wpedantic)
endif()
