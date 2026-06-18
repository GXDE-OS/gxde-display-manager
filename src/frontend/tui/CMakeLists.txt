cmake_minimum_required(VERSION 3.17)
project(gxdm-frontend-tui LANGUAGES CXX VERSION 0.9)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

include_directories(../../../)

add_executable(gxdm-frontend-tui
  main.cc
)

target_link_libraries(gxdm-frontend-tui
  gxdm-utils
  gxdm-backend
)
