file(GLOB_RECURSE RTYPE_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(rtype STATIC ${RTYPE_SRC})

target_compile_options(rtype PRIVATE
    -W -Wall -Wextra -Werror -Wunused-result
)

target_include_directories(rtype PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(rtype PRIVATE
    game
)
