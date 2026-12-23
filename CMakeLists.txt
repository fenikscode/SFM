cmake_minimum_required(VERSION 4.3.0)

project(SFM LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)
add_compile_options(-Wall -Wextra -Wpedantic)


add_subdirectory(src)
add_subdirectory(app)