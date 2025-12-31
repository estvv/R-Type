#!/bin/bash
set -e

VCPKG_TOOLCHAIN="./vcpkg/scripts/buildsystems/vcpkg.cmake"

build_linux () {
    rm -rf build_linux

    echo "Building for Linux..."
    cmake -B build_linux \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_TOOLCHAIN_FILE="$VCPKG_TOOLCHAIN"

    cmake --build build_linux --config Release --parallel $(nproc)
    (cd build_linux && cpack -G ZIP -C Release)
}

build_windows () {
    rm -rf build_windows

    echo "Building for Windows..."
    cmake -B build_windows \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_TOOLCHAIN_FILE="$VCPKG_TOOLCHAIN" \
        -DVCPKG_TARGET_TRIPLET=x64-mingw-dynamic \
        -DCMAKE_SYSTEM_NAME=Windows \
        -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++ \
        -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres \
        -DVCPKG_APPLOCAL_DEPS=OFF

    cmake --build build_windows --config Release --parallel $(nproc)
    (cd build_windows && cpack -G ZIP -C Release)
}

BUILD_LINUX=false
BUILD_WINDOWS=false

if [ $# -eq 0 ]; then
    BUILD_LINUX=true
    BUILD_WINDOWS=true
else
    for arg in "$@"
    do
        case $arg in
            --linux|-l)
            BUILD_LINUX=true
            ;;
            --windows|-w)
            BUILD_WINDOWS=true
            ;;
            --help|-h)
            echo "Usage: $0 [options]"
            echo "Options:"
            echo "  --linux, -l    Build only for Linux"
            echo "  --windows, -w  Build only for Windows"
            echo "  (No arguments builds both)"
            exit 0
            ;;
            *)
            echo "Unknown argument: $arg"
            exit 1
            ;;
        esac
    done
fi

if [ "$BUILD_LINUX" = true ]; then
    build_linux
fi

if [ "$BUILD_WINDOWS" = true ]; then
    build_windows
fi

echo "Selected builds finished successfully."
