file(GLOB_RECURSE GAME_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(rtype_game STATIC ${GAME_SRC})

target_compile_options(rtype_game PRIVATE
    -W -Wall -Wextra -Werror -Wunused-result
)

target_include_directories(rtype_game PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(rtype_game PRIVATE
    engine
)
