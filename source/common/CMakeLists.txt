find_package(asio CONFIG REQUIRED)

file(GLOB_RECURSE COMMON_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(common STATIC ${COMMON_SRC})

target_compile_options(common PRIVATE
    -W -Wall -Wextra -Werror
)

target_include_directories(common PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(common PUBLIC asio::asio)
