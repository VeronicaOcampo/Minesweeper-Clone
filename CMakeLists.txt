cmake_minimum_required(VERSION 3.16)
project(HelloSFML)

set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -std=c++11")
set(SOURCE_FILES
        main.cpp
        windows.h
        game_stuff.h
        windowsCPP.cpp
        game_stuffCPP.cpp
        windows.h)

add_executable(HelloSFML ${SOURCE_FILES})
find_package(SFML 2.5.1 COMPONENTS system window graphics network audio REQUIRED)
target_link_libraries(HelloSFML sfml-system sfml-window sfml-graphics sfml-audio sfml-network)