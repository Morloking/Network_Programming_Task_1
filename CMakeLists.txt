cmake_minimum_required (VERSION 3.22)

project(homework_1)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)


add_executable(homework_1
main.cpp
client.h
client.cpp
)

if(WIN32)
    target_link_libraries(homework_1 PRIVATE ws2_32)
endif()