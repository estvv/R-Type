find_package(asio CONFIG REQUIRED)
find_package(lz4 CONFIG REQUIRED)

file(GLOB_RECURSE GAME_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(game SHARED ${GAME_SRC})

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
    asio::asio
    lz4::lz4
)

if(WIN32)
    target_link_libraries(game PUBLIC ws2_32 wsock32)
endif()

install(TARGETS game
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION bin
)

if(BUILD_SDK)
    install(TARGETS engine
        ARCHIVE DESTINATION lib
    )
endif()
