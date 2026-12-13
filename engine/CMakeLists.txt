file(GLOB_RECURSE srcFiles CONFIGURE_DEPENDS "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp")

add_executable(engine
    engineMain.cpp
    ${srcFiles}
)

target_include_directories(engine PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")
