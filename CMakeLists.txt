cmake_minimum_required(VERSION 3.20)
project(PacketSchedulerSim LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 20)
add_executable(app main.cpp scheduler.cpp)