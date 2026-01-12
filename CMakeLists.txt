cmake_minimum_required(VERSION 3.10)

set(RTYPE_VERSION "0.1")
project(RTypeProject VERSION ${RTYPE_VERSION} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
set(CMAKE_INSTALL_RPATH "$ORIGIN")

if(MSVC)
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)

    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
    set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/lib)
endif()

option(BUILD_CLIENT "Build the R-Type client" ON)
option(BUILD_SERVER "Build the R-Type server" ON)

option(BUILD_SDK "Install development files (.lib, headers)" OFF)

if(NOT MSVC)
    add_compile_options(
        $<$<CONFIG:DEBUG>:-g3>
    )
endif()

add_subdirectory(source/engines/engine)
add_subdirectory(source/engines/game)
add_subdirectory(source/rtype/rtype)

if (BUILD_CLIENT)
    add_subdirectory(source/engines/graphic)
    add_subdirectory(source/rtype/client)
endif()

if (BUILD_SERVER)
    add_subdirectory(source/rtype/server)
endif()

option(BUILD_TESTS "Build unit tests" OFF)

if (BUILD_TESTS)
    enable_testing()
    add_subdirectory(tests)
endif()

file(GLOB_RECURSE ALL_SRC
    "${CMAKE_SOURCE_DIR}/source/*.hpp"
    "${CMAKE_SOURCE_DIR}/source/*.tpp"
    "${CMAKE_SOURCE_DIR}/source/*.cpp"
)

if(WIN32)
    set(WIN_DEFINES
        _WIN32_WINNT=0x0601
        WIN32_LEAN_AND_MEAN
        NOGDI
        NOUSER
        _CRT_SECURE_NO_WARNINGS
    )

    target_compile_definitions(engine PUBLIC ${WIN_DEFINES})
    target_compile_definitions(game PUBLIC ${WIN_DEFINES})
    target_compile_definitions(graphic PUBLIC ${WIN_DEFINES})
    target_compile_definitions(rtype PUBLIC ${WIN_DEFINES})

    target_compile_definitions(r-type_client PRIVATE ${WIN_DEFINES})
    target_compile_definitions(r-type_server PRIVATE ${WIN_DEFINES})

    if(NOT MSVC)
        target_link_options(r-type_client PRIVATE -static)
        target_link_options(r-type_server PRIVATE -static)
    endif()
endif()

find_program(CLANG_TIDY_EXE NAMES clang-tidy)

if(CLANG_TIDY_EXE)
    add_custom_target(
        linter
        COMMAND ${CLANG_TIDY_EXE} -p ${CMAKE_BINARY_DIR} --warnings-as-errors='*' ${ALL_SRC}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    )

    add_custom_target(
        linter-dev
        COMMAND ${CMAKE_SOURCE_DIR}/scripts/linter_dev.sh ${CLANG_TIDY_EXE} ${CMAKE_BINARY_DIR}
        WORKING_DIRECTORY ${CMAKE_SOURCE_DIR}
    )
endif()

find_program(CLANG_FORMAT_EXE NAMES clang-format)

if(CLANG_FORMAT_EXE)
    add_custom_target(
        format
        COMMAND ${CLANG_FORMAT_EXE} -i ${ALL_SRC}
        COMMENT "Applying clang-format to source files..."
    )

    add_custom_target(
        check-format
        COMMAND ${CLANG_FORMAT_EXE} --dry-run --Werror ${ALL_SRC}
        COMMENT "Checking code formatting..."
    )
endif()

# Release packaging
set(CPACK_PACKAGE_NAME "R-Type")
set(CPACK_PACKAGE_VERSION ${RTYPE_VERSION})
set(CPACK_GENERATOR "ZIP")
set(CPACK_PACKAGE_INSTALL_DIRECTORY "RType")

include(CPack)

install(DIRECTORY "${CMAKE_SOURCE_DIR}/config" DESTINATION bin)

if(WIN32)
    file(GLOB VCPKG_BIN_DIRS "${CMAKE_BINARY_DIR}/vcpkg_installed/*/bin")

    foreach(DIR ${VCPKG_BIN_DIRS})
        install(DIRECTORY "${DIR}/"
                DESTINATION bin
                FILES_MATCHING
                PATTERN "*.dll"
                PATTERN "*gtest*" EXCLUDE
                PATTERN "*gmock*" EXCLUDE
        )
    endforeach()

    if(CMAKE_CXX_COMPILER_ID STREQUAL "GNU")
        execute_process(
            COMMAND ${CMAKE_CXX_COMPILER} -print-file-name=libstdc++.dll.a
            OUTPUT_VARIABLE MINGW_IMPLIB_PATH
            OUTPUT_STRIP_TRAILING_WHITESPACE
        )

        if(EXISTS "${MINGW_IMPLIB_PATH}")
            get_filename_component(MINGW_IMPLIB_REAL "${MINGW_IMPLIB_PATH}" REALPATH)
            get_filename_component(MINGW_LIB_DIR "${MINGW_IMPLIB_REAL}" DIRECTORY)
            get_filename_component(MINGW_ROOT_DIR "${MINGW_LIB_DIR}" DIRECTORY)
            set(MINGW_BIN_DIR "${MINGW_ROOT_DIR}/bin")

            if(EXISTS "${MINGW_BIN_DIR}")
                install(DIRECTORY "${MINGW_BIN_DIR}/"
                    DESTINATION bin
                    FILES_MATCHING
                    PATTERN "*.dll"
                )
            endif()
        endif()
    endif()
endif()
