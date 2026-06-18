cmake_minimum_required(VERSION 3.17)
project(gxdm-frontend-deepin LANGUAGES CXX VERSION 0.9)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

include_directories(../../../)

add_executable(gxdm-frontend-deepin
  main.cc
)

target_link_libraries(gxdm-frontend-deepin
  gxdm-utils
  gxdm-backend
)
