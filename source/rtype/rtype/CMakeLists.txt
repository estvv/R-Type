file(GLOB_RECURSE RTYPE_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(rtype SHARED ${RTYPE_SRC})

if(MSVC)
    target_compile_options(rtype PRIVATE
        /W4
        /WX
    )
else()
    target_compile_options(rtype PRIVATE
        -W -Wall -Wextra -Werror -Wunused-result
    )
endif()

target_include_directories(rtype PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(rtype PRIVATE
    game
)

install(TARGETS rtype
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION bin
)

if(BUILD_SDK)
    install(TARGETS engine
        ARCHIVE DESTINATION lib
    )
endif()
