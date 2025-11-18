file(GLOB_RECURSE ENGINE_SRC "${CMAKE_CURRENT_SOURCE_DIR}/source/*.cpp")

add_library(engine STATIC ${ENGINE_SRC})

target_sources(engine PRIVATE ${ENGINE_SRC})

target_include_directories(engine PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(engine PUBLIC
    common
)
