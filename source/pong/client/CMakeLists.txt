find_package(raylib CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

file(GLOB_RECURSE CLIENT_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_executable(pong_client ${CLIENT_SRC})

if(MSVC)
    target_compile_options(pong_client PRIVATE
        /W4
        /WX
    )
else()
    target_compile_options(pong_client PRIVATE
        -W -Wall -Wextra -Werror -Wunused-result
    )
endif()

target_include_directories(pong_client PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/source/engines/engine/include"
    "${CMAKE_SOURCE_DIR}/source/engines/graphic/include"
)

target_link_libraries(pong_client PRIVATE
    game
    graphic
    rtype # Maybe not needed if I don't use rtype stuff, but good to have if I use some shared utils
)

add_custom_command(TARGET pong_client POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:pong_client>/assets
)

install(TARGETS pong_client RUNTIME DESTINATION bin)
