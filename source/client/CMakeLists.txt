file(GLOB_RECURSE CLIENT_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_executable(r-type_client ${CLIENT_SRC})

target_include_directories(r-type_client PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(r-type_client PRIVATE
    engine
    common
)
