cmake_minimum_required(VERSION 3.10.2)


project(Tetris)

add_executable(${PROJECT_NAME} main.cpp fonts.cpp pieces.cpp lib.cpp rendering.cpp 
graphics.cpp collision.cpp)


target_include_directories(${PROJECT_NAME} PRIVATE ${CMAKE_CURRENT_SOURCE_DIR}/include
../lib/ ../vendor/SDL3/include)

target_link_libraries(${PROJECT_NAME} PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/../lib/o/libSDL3.so
    ${CMAKE_CURRENT_SOURCE_DIR}/../lib/o/libSDL3.so.0
    ${CMAKE_CURRENT_SOURCE_DIR}/../lib/o/libSDL3.so.0.4.10)

    