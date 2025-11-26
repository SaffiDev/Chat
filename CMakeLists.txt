cmake_minimum_required(VERSION 3.31)
project(ServerThing)

set(CMAKE_CXX_STANDARD 26)

add_executable(Server server.cpp)
target_link_libraries(Server ws2_32)

add_executable(Client client.cpp
        common.h
)
target_link_libraries(Client ws2_32)