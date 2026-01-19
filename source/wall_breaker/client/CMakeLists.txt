find_package(raylib CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

file(GLOB_RECURSE CLIENT_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_executable(wall_breaker_client ${CLIENT_SRC})

if(MSVC)
    target_compile_options(wall_breaker_client PRIVATE
        /W4
        /WX
    )
else()
    target_compile_options(wall_breaker_client PRIVATE
        -W -Wall -Wextra -Werror -Wunused-result
    )
endif()

target_include_directories(wall_breaker_client PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
    "${CMAKE_SOURCE_DIR}/source/engines/engine/include"
    "${CMAKE_SOURCE_DIR}/source/engines/graphic/include"
    "${CMAKE_SOURCE_DIR}/source/engines/game/include"
)

target_link_libraries(wall_breaker_client PRIVATE
    game
    graphic
    rtype
)

add_custom_command(TARGET wall_breaker_client POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:wall_breaker_client>/assets
)

install(TARGETS wall_breaker_client RUNTIME DESTINATION bin)
