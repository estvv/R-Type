cmake_minimum_required(VERSION 3.10)

project(RTypeProject CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_compile_options(
    $<$<CONFIG:DEBUG>:-g3>
)

# --- LINTER (clang-tidy) ---
file(GLOB_RECURSE LINTER_FILES
    "${CMAKE_SOURCE_DIR}/source/engine/include/*.hpp"
    "${CMAKE_SOURCE_DIR}/source/engine/source/*.cpp"
    "${CMAKE_SOURCE_DIR}/source/client/include/*.hpp"
    "${CMAKE_SOURCE_DIR}/source/client/source/*.cpp"
    "${CMAKE_SOURCE_DIR}/source/server/include/*.hpp"
    "${CMAKE_SOURCE_DIR}/source/server/source/*.cpp"
    "${CMAKE_SOURCE_DIR}/source/common/include/*.hpp"
    "${CMAKE_SOURCE_DIR}/source/common/source/*.cpp"
)

find_program(CLANG_TIDY_EXE NAMES clang-tidy)

if(CLANG_TIDY_EXE)
    add_custom_target(
        linter
        COMMAND ${CLANG_TIDY_EXE} -p ${CMAKE_BINARY_DIR} --warnings-as-errors='*' ${LINTER_FILES}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    )

    add_custom_target(
        linter-dev
        COMMAND ${CMAKE_SOURCE_DIR}/linter_dev.sh
        ${CLANG_TIDY_EXE}
        ${CMAKE_BINARY_DIR}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    )
endif()

# --- FORMATTER (clang-format) ---
file(GLOB_RECURSE FORMAT_FILES
    "${CMAKE_SOURCE_DIR}/source/client/include/*.hpp"
    "${CMAKE_SOURCE_DIR}/source/client/include/*.tpp"
    "${CMAKE_SOURCE_DIR}/source/client/source/*.cpp"
    "${CMAKE_SOURCE_DIR}/source/server/include/*.hpp"
    "${CMAKE_SOURCE_DIR}/source/server/include/*.tpp"
    "${CMAKE_SOURCE_DIR}/source/server/source/*.cpp"
    "${CMAKE_SOURCE_DIR}/source/common/include/*.hpp"
    "${CMAKE_SOURCE_DIR}/source/common/include/*.tpp"
    "${CMAKE_SOURCE_DIR}/source/common/source/*.cpp"
)

find_program(CLANG_FORMAT_EXE NAMES clang-format)

if(CLANG_FORMAT_EXE)
    add_custom_target(
        format
        COMMAND ${CLANG_FORMAT_EXE} -i ${FORMAT_FILES}
        COMMENT "Applying clang-format to source files..."
    )

    add_custom_target(
        check-format
        COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${FORMAT_FILES}
        COMMENT "Checking code formatting..."
    )
endif()

add_subdirectory(source/common)
add_subdirectory(source/client)
add_subdirectory(source/server)