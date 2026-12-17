cmake_minimum_required(VERSION 3.20)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(customEngine LANGUAGES CXX)

if(MSVC)
    add_compile_options(/Zc:preprocessor)
endif()

add_subdirectory(engine)
add_subdirectory(HashingExperiments EXCLUDE_FROM_ALL)