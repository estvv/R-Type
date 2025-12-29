find_package(nlohmann_json CONFIG REQUIRED)

file(GLOB_RECURSE ENGINE_SRC "source/*.cpp")

add_library(engine SHARED ${ENGINE_SRC})

if(WIN32)
    target_compile_definitions(engine PUBLIC _USE_MATH_DEFINES)
endif()

if(MSVC)
    target_compile_options(engine PRIVATE
        /W4
        /WX
    )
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

install(TARGETS engine
    RUNTIME DESTINATION bin
    LIBRARY DESTINATION bin
)

if(BUILD_SDK)
    install(TARGETS engine
        ARCHIVE DESTINATION lib
    )
endif()
