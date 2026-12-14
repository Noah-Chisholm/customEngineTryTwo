file(GLOB_RECURSE srcFiles CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(engine
    engineMain.cpp
    ${srcFiles}
)

message(STATUS "Source directory: ${CMAKE_CURRENT_SOURCE_DIR}")
message(STATUS "Source files: ${srcFiles}")
message(STATUS "Include directory: ${CMAKE_CURRENT_SOURCE_DIR}/include")

target_include_directories(engine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
