cmake_minimum_required(VERSION 3.20)
project(CrashTrackerExample LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(.. CrashTracker)

add_executable(example main.cpp)
target_link_libraries(example PRIVATE CrashTrackerHandleLib)
