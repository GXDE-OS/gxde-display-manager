cmake_minimum_required(VERSION 3.17)
project(gxdm-utils LANGUAGES CXX VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

include_directories(../../)

add_library(gxdm-utils SHARED
  logger/ansi_escape_code_def.h
  logger/logger.h
  logger/logger.cc
)
