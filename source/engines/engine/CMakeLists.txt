find_package(nlohmann_json CONFIG REQUIRED)

file(GLOB_RECURSE ENGINE_SRC "source/*.cpp")

add_library(engine STATIC ${ENGINE_SRC})

if(MSVC)
    target_compile_options(engine PRIVATE
        /W4
        /WX
    )
    target_compile_definitions(engine PUBLIC _USE_MATH_DEFINES)
else()
    target_compile_options(engine PRIVATE
        -W -Wall -Wextra -Werror -Wunused-result
    )
endif()

target_include_directories(engine PUBLIC
    "${CMAKE_CURRENT_SOURCE_DIR}/include"
)

target_link_libraries(engine PUBLIC
    nlohmann_json::nlohmann_json
)
