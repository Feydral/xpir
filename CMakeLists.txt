cmake_minimum_required(VERSION 3.21)

project(xpir
    VERSION 1.0.0
    LANGUAGES C
)

set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_C_EXTENSIONS OFF)

file(GLOB_RECURSE XPIR_SOURCES CONFIGURE_DEPENDS
    "${CMAKE_CURRENT_SOURCE_DIR}/src/*.c"
)

add_library(xpir STATIC ${XPIR_SOURCES})
add_library(xpir::xpir ALIAS xpir)

target_compile_features(xpir PUBLIC c_std_23)
target_include_directories(xpir PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include)
target_compile_options(xpir PRIVATE -Wall -Wextra -Wpedantic)

add_executable(example example/main.c)
target_link_libraries(example PRIVATE xpir::xpir)
target_compile_options(example PRIVATE -Wall -Wextra -Wpedantic)
