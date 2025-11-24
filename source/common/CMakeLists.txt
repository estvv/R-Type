include(FetchContent)
FetchContent_Declare(
    asio
    GIT_REPOSITORY https://github.com/chriskohlhoff/asio.git
    GIT_TAG        asio-1-30-2
)
FetchContent_MakeAvailable(asio)

file(GLOB_RECURSE COMMON_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(common STATIC ${COMMON_SRC})

target_compile_options(common PRIVATE
    -W -Wall -Wextra -Werror
)

target_include_directories(common PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${asio_SOURCE_DIR}/include"
)

target_compile_definitions(common PUBLIC
    ASIO_STANDALONE
)
