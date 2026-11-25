cmake_minimum_required(VERSION 4.2)
project(reddit_popularity_explorer)

set(CMAKE_CXX_STANDARD 20)

add_executable(reddit_popularity_explorer main.cpp
        Post.h
        Sorting.h
        Sorting.cpp
        Benchmark.cpp
        Benchmark.h
        Parsing.cpp
        Parsing.h)
