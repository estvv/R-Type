file(GLOB_RECURSE SERVER_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_executable(rtype_server ${SERVER_SRC})

target_compile_options(rtype_server PRIVATE
    -W -Wall -Wextra -Werror -Wunused-result
)

target_include_directories(rtype_server PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(rtype_server PRIVATE
    game
)
