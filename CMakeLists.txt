cmake_minimum_required(VERSION 3.20)
project(CrashTrackerHandleLibCPP VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_library(CrashTrackerHandleLib STATIC
    src/crash_reporter.cpp
)
target_include_directories(CrashTrackerHandleLib PUBLIC include)
target_link_libraries(CrashTrackerHandleLib PUBLIC dbghelp)
if(MSVC)
    target_compile_definitions(CrashTrackerHandleLib PRIVATE _WIN32)
endif()