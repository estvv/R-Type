find_package(raylib CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

file(GLOB_RECURSE CLIENT_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_executable(rtype_client ${CLIENT_SRC})

target_compile_options(rtype_client PRIVATE
    -W -Wall -Wextra -Werror -Wunused-result
)

target_include_directories(rtype_client PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(rtype_client PRIVATE
    game
    graphic
)

if(WIN32)
    target_link_libraries(rtype_client PRIVATE winmm)
endif()

add_custom_command(TARGET rtype_client POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:rtype_client>/assets
)
