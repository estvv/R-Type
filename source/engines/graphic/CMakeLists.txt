find_package(raylib CONFIG REQUIRED)
find_package(glfw3 CONFIG REQUIRED)

file(GLOB_RECURSE GRAPHIC_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(graphic SHARED ${GRAPHIC_SRC})

if(MSVC)
    target_compile_options(graphic PRIVATE
        /W4 /WX
    )
else()
    target_compile_options(graphic PRIVATE
        -W -Wall -Wextra -Werror -Wunused-result
    )
endif()

target_include_directories(graphic PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(graphic PUBLIC
    engine
    rtype
    raylib
    glfw
)

if(WIN32)
    target_link_libraries(graphic PUBLIC winmm)
endif()

add_custom_command(TARGET graphic POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
    ${CMAKE_SOURCE_DIR}/assets
    $<TARGET_FILE_DIR:graphic>/assets
)

install(TARGETS graphic
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION bin
)

if(BUILD_SDK)
    install(TARGETS engine
        ARCHIVE DESTINATION lib
    )
endif()
