file(GLOB_RECURSE UTILS_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(utils STATIC ${UTILS_SRC})

target_compile_options(utils PRIVATE
    -W -Wall -Wextra -Werror -Wunused-result
)

target_include_directories(utils PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)
