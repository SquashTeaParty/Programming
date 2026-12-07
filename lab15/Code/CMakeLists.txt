cmake_minimum_required(VERSION 3.12)
project(App_cpp VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

file(GLOB_RECURSE PROJECT_SOURCES CONFIGURE_DEPENDS "src/*.cpp")

list(REMOVE_ITEM PROJECT_SOURCES "${CMAKE_CURRENT_SOURCE_DIR}/src/main.cpp")

add_library(app_lib ${PROJECT_SOURCES})

target_include_directories(app_lib PUBLIC src)

add_executable(main_app src/main.cpp)
target_link_libraries(main_app PRIVATE app_lib)
