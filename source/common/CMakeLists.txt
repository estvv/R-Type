find_package(asio CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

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

target_link_libraries(common PUBLIC asio::asio)
target_link_libraries(common PUBLIC nlohmann_json::nlohmann_json)
