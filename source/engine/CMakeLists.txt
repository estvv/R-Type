find_package(asio CONFIG REQUIRED)
find_package(nlohmann_json CONFIG REQUIRED)

file(GLOB_RECURSE ENGINE_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(engine STATIC ${ENGINE_SRC})

target_compile_options(engine PRIVATE
    -W -Wall -Wextra -Werror -Wunused-result
)

target_include_directories(engine PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(engine PUBLIC
    utils
    asio::asio
    nlohmann_json::nlohmann_json
)

if(WIN32)
    target_link_libraries(engine PUBLIC ws2_32 wsock32)
endif()
