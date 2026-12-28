cmake_minimum_required(VERSION 3.16)

project(Mem_analyzer VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_BUILD_TYPE Debug)

find_package(Curses REQUIRED)

add_executable(Mem_analyzer
    src/main.cpp
    src/system.cpp 
    src/processing.cpp
    src/display.cpp
    src/monitoring.cpp
)

target_include_directories(Mem_analyzer PRIVATE
    ${PROJECT_SOURCE_DIR}/include
    ${CURSES_INCLUDE_DIRS}
)

target_link_libraries(Mem_analyzer PRIVATE
    ${CURSES_LIBRARIES}
)