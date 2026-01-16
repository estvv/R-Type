file(GLOB_RECURSE SERVER_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

find_package(SQLite3 REQUIRED)

add_executable(r-type_server ${SERVER_SRC})

if(MSVC)
    target_compile_options(r-type_server PRIVATE
        /W4
        /WX
    )
else()
    target_compile_options(r-type_server PRIVATE
        -W -Wall -Wextra -Werror -Wunused-result
    )
endif()

target_include_directories(r-type_server PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(r-type_server PRIVATE
    game
    rtype
    SQLite::SQLite3
)

install(TARGETS r-type_server RUNTIME DESTINATION bin)
