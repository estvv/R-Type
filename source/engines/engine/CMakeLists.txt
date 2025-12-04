file(GLOB_RECURSE ENGINE_SRC "source/*.cpp")

add_library(engine STATIC ${ENGINE_SRC})

target_compile_options(engine PRIVATE
    -W -Wall -Wextra -Werror -Wunused-result
)

target_include_directories(engine PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
