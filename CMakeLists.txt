cmake_minimum_required(VERSION 3.22.1)
project(weather VERSION 1.0 DESCRIPTION "rcs" LANGUAGES CXX)

# Set the C++ language standard.
#
# Using C++23.
set(CMAKE_CXX_STANDARD 23)
# Require the compiler to support exactly this standard.
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Flag to set the binaries output directory.
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/bin)

# Flag to generate compile_commands.json (Useful for clangd).
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Aplication name.
set(APP_NAME "rcs")

# Recursively searches for all .cpp files in src/ and subdirectories.
file(GLOB_RECURSE SOURCES CONFIGURE_DEPENDS
    src/*.cpp
)

# Create the executable called ${APP_NAME} using the source files found and main.cpp.
add_executable(${APP_NAME} ${SOURCES} src/main.cpp)

# Includes.
target_include_directories(${APP_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include)
# Includes.
target_include_directories(${APP_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/lib)

# Set compilation flags.
target_compile_options(${APP_NAME} PRIVATE
    -Wall
    -Wextra
    # -Wpedantic
    # -Wno-deprecated
    # -Wshadow
    # -Wconversion
    # -Wsign-conversion
    # -Wnull-dereference
    # -Wnon-virtual-dtor
    # -march=native
    -O3
)
