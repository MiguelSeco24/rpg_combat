cmake_minimum_required(VERSION 3.16)
project(rpg_combat LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(rpg_combat src/main.cpp)
target_include_directories(rpg_combat PRIVATE include)
target_compile_options(rpg_combat PRIVATE -Wall -Wextra)
