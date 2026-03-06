cmake_minimum_required(VERSION 3.15)
project(CppWebServer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Find Threads
find_package(Threads REQUIRED)

# Source Files
set(SOURCES
    src/main.cpp
    src/network/Socket.cpp
    src/network/Server.cpp
    src/http/Request.cpp
    src/http/Response.cpp
    src/http/Parser.cpp
    src/threadpool/ThreadPool.cpp
    src/utils/MimeTypes.cpp
    src/utils/Logger.cpp
)

# Executable
add_executable(webserver ${SOURCES})

# Link Libraries
target_link_libraries(webserver PRIVATE Threads::Threads)

# Compiler Warnings & Sanitizers (Debug Mode)
if(CMAKE_BUILD_TYPE STREQUAL "Debug")
    target_compile_options(webserver PRIVATE -Wall -Wextra -pedantic -fsanitize=address -fsanitize=undefined)
    target_link_options(webserver PRIVATE -fsanitize=address -fsanitize=undefined)
endif()

# Include Directories
target_include_directories(webserver PRIVATE ${CMAKE_SOURCE_DIR}/include)