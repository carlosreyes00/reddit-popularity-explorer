cmake_minimum_required(VERSION 3.16)
project(reddit_popularity_explorer)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

if(CMAKE_EXPORT_COMPILE_COMMANDS)
  set(CMAKE_CXX_STANDARD_INCLUDE_DIRECTORIES 
      ${CMAKE_CXX_IMPLICIT_INCLUDE_DIRECTORIES})
endif()

find_package(Qt6 REQUIRED COMPONENTS Core Widgets)

qt_standard_project_setup()

qt_add_executable(reddit_popularity_explorer main.cpp
        Post.h
        Sorting.h
        Sorting.cpp
        Benchmark.cpp
        Benchmark.h
        Parsing.cpp
        Parsing.h
		Application.cpp
		Application.h)

target_link_libraries(reddit_popularity_explorer PRIVATE Qt6::Core)
target_link_libraries(reddit_popularity_explorer PRIVATE Qt6::Widgets)
