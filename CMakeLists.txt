cmake_minimum_required(VERSION 3.20)
project(PacketSchedulerSim LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Shared code: the schedulers and the simulation
add_library(scheduler src/scheduler.cpp)
target_include_directories(scheduler PUBLIC include)
target_compile_options(scheduler PRIVATE -Wall -Wextra)

# The program
add_executable(app src/main.cpp)
target_compile_options(app PRIVATE -Wall -Wextra)
target_link_libraries(app PRIVATE scheduler)



#clang++ -std=c++20 -Wall -Wextra main.cpp -o app
#-std=c++20	set(CMAKE_CXX_STANDARD 20)
#-g	-DCMAKE_BUILD_TYPE=Debug
#main.cpp	add_executable(app src/main.cpp)
#scheduler.cpp	add_library(scheduler src/scheduler.cpp)
#-o app add_executable(app src/main.cpp)