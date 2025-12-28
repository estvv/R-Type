#!/bin/bash
set -e

VCPKG_TOOLCHAIN="./vcpkg/scripts/buildsystems/vcpkg.cmake"

build_linux () {
    cmake -B build_linux \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_TOOLCHAIN_FILE="$VCPKG_TOOLCHAIN"

    cmake --build build_linux --config Release --parallel $(nproc)
    (cd build_linux && cpack -G ZIP -C Release)
}

build_windows () {
    cmake -B build_windows \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_TOOLCHAIN_FILE="$VCPKG_TOOLCHAIN" \
        -DVCPKG_TARGET_TRIPLET=x64-mingw-dynamic \
        -DCMAKE_SYSTEM_NAME=Windows \
        -DVCPKG_TARGET_TRIPLET=x64-mingw-dynamic \
        -DCMAKE_CXX_COMPILER=x86_64-w64-mingw32-g++ \
        -DCMAKE_RC_COMPILER=x86_64-w64-mingw32-windres \
        -DVCPKG_APPLOCAL_DEPS=OFF

    cmake --build build_windows --config Release --parallel $(nproc)
    (cd build_windows && cpack -G ZIP -C Release)
}

# Clean previous builds
rm -rf build_linux build_windows

echo "Building for Linux..."
build_linux

echo "Building for Windows..."
build_windows

echo "Build finished successfully."
