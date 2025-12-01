file(GLOB_RECURSE SERVER_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_executable(r-type_server ${SERVER_SRC})

target_compile_options(r-type_server PRIVATE
    -W -Wall -Wextra -Werror -Wunused-result
)

target_include_directories(r-type_server PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(r-type_server PRIVATE
    engine
    rtype_game
)
