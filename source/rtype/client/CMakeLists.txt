find_package(raylib CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

file(GLOB_RECURSE CLIENT_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_executable(r-type_client ${CLIENT_SRC})

if(MSVC)
    target_compile_options(r-type_client PRIVATE
        /W4
        /WX
    )
else()
    target_compile_options(r-type_client PRIVATE
        -W -Wall -Wextra -Werror -Wunused-result
    )
endif()

target_include_directories(r-type_client PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(r-type_client PRIVATE
    game
    graphic
    rtype
)

add_custom_command(TARGET r-type_client POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:r-type_client>/assets
)

install(TARGETS r-type_client RUNTIME DESTINATION bin)

install(DIRECTORY "${CMAKE_SOURCE_DIR}/assets" DESTINATION bin)
