cmake_minimum_required(VERSION 3.20)
project(multi LANGUAGES CXX C)

add_library(multi STATIC timesTwo.cpp timesThree.cpp timesFour.cpp)
