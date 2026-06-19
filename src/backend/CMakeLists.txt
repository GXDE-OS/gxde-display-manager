cmake_minimum_required(VERSION 3.17)
project(gxdm-backend LANGUAGES CXX VERSION 0.9)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

include_directories(../../)

add_library(gxdm-backend
  connection/connection.h
  connection/connection.cc
  global_def/global.h
  sessions/sessions.h
  sessions/sessions.cc
)

target_link_libraries(gxdm-backend
  gxdm-utils
)
