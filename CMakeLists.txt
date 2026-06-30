cmake_minimum_required(VERSION 3.16)
project(BaseDefense LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

file(GLOB FONTES src/*.cpp)
add_executable(base-defense ${FONTES})

target_include_directories(base-defense PRIVATE include)
target_link_libraries(base-defense sfml-graphics sfml-window sfml-system)
