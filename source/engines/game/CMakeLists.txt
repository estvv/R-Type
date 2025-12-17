find_package(asio CONFIG REQUIRED)

file(GLOB_RECURSE GAME_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(game STATIC ${GAME_SRC})

if(MSVC)
    target_compile_options(game PRIVATE
        /W4 /WX
    )
else()
    target_compile_options(game PRIVATE
        -W -Wall -Wextra -Werror -Wunused-result
    )
endif()

target_include_directories(game PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(game PUBLIC
    engine
    rtype
    asio::asio
)

if(WIN32)
    target_link_libraries(game PUBLIC ws2_32 wsock32)
endif()
