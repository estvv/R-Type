cmake_minimum_required(VERSION 3.10)

set(RTYPE_VERSION "0.2")
project(RTypeProject VERSION ${RTYPE_VERSION} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_WINDOWS_EXPORT_ALL_SYMBOLS ON)
set(CMAKE_INSTALL_RPATH "$ORIGIN")

if(WIN32) # Changed from MSVC to WIN32 to include MinGW
    set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
    # Put DLLs in 'bin' too so they are next to the .exe
    set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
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

option(BUILD_POC "Build the POCs" OFF)

option(BUILD_PONG "Build the Pong POC" ${BUILD_POC})

if (BUILD_PONG)
    add_subdirectory(source/pong/client)
endif()

option(BUILD_WALL_BREAKER "Build the Wall Breaker POC" ${BUILD_POC})

if (BUILD_WALL_BREAKER)
    add_subdirectory(source/wall_breaker/client)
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

if(MINGW)
    execute_process(
        COMMAND ${CMAKE_CXX_COMPILER} -print-file-name=libstdc++.a
        OUTPUT_VARIABLE MINGW_LIBSTDCPP_PATH
        OUTPUT_STRIP_TRAILING_WHITESPACE
    )
    get_filename_component(MINGW_GCC_LIB_DIR "${MINGW_LIBSTDCPP_PATH}" DIRECTORY)

    set(MINGW_SYS_ROOT "/usr/x86_64-w64-mingw32")

    set(REQUIRED_MINGW_DLLS
        "libgcc_s_seh-1.dll"
        "libstdc++-6.dll"
        "libwinpthread-1.dll"
    )

    set(FOUND_DEPENDENCY_DLLS "")

    foreach(DLL_NAME ${REQUIRED_MINGW_DLLS})
        find_file(PATH_${DLL_NAME}
            NAMES ${DLL_NAME}
            HINTS
                "${MINGW_GCC_LIB_DIR}"

                "${MINGW_SYS_ROOT}/lib"
                "${MINGW_SYS_ROOT}/bin"

                "/usr/lib"
                "/usr/bin"
            NO_DEFAULT_PATH
        )

        if (PATH_${DLL_NAME})
            message(STATUS "Found MinGW DLL: ${PATH_${DLL_NAME}}")
            list(APPEND FOUND_DEPENDENCY_DLLS "${PATH_${DLL_NAME}}")
        endif()

        unset(PATH_${DLL_NAME} CACHE)
    endforeach()

    if(NOT DEFINED VCPKG_TARGET_TRIPLET)
        set(VCPKG_TARGET_TRIPLET "x64-mingw-dynamic")
    endif()

    set(VCPKG_BIN_DIR "${CMAKE_BINARY_DIR}/vcpkg_installed/${VCPKG_TARGET_TRIPLET}/bin")

    file(GLOB VCPKG_GENERATED_DLLS "${VCPKG_BIN_DIR}/*.dll")

    if(VCPKG_GENERATED_DLLS)
        list(FILTER VCPKG_GENERATED_DLLS EXCLUDE REGEX "gtest|gmock")

        message(STATUS "Deploying Vcpkg DLLs: ${VCPKG_GENERATED_DLLS}")
        list(APPEND FOUND_DEPENDENCY_DLLS ${VCPKG_GENERATED_DLLS})
    else()
        message(WARNING "No Vcpkg DLLs found in ${VCPKG_BIN_DIR}.")
    endif()

    add_custom_target(copy_windows_dependencies ALL
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
            ${FOUND_DEPENDENCY_DLLS}
            "${CMAKE_RUNTIME_OUTPUT_DIRECTORY}"
        COMMENT "Copying Runtime Dependencies (MinGW + Vcpkg) to bin/..."
    )

    install(FILES ${FOUND_DEPENDENCY_DLLS} DESTINATION bin)
endif()
