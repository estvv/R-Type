FROM debian:bookworm-slim

WORKDIR /app

# Copy source files
COPY ./source /app/source
COPY ./assets /app/assets
COPY ./CMakeLists.txt /app/CMakeLists.txt
COPY ./CMakePresets.json /app/CMakePresets.json
COPY ./vcpkg.json /app/vcpkg.json
COPY ./vcpkg /app/vcpkg

# Install dependencies
RUN apt-get update && apt-get install -y \
    curl \
    zip \
    unzip \
    tar \
    cmake \
    build-essential \
    pkg-config \
    git \
    libx11-dev \
    libxcursor-dev \
    libxrandr-dev \
    libxinerama-dev \
    libxi-dev \
    libgl1-mesa-dev \
    libglu1-mesa-dev \
    && rm -rf /var/lib/apt/lists/*

# Build vcpkg and install dependencies
RUN ./vcpkg/bootstrap-vcpkg.sh

# Install dependencies via vcpkg
RUN cmake \
    -B build \
    -S . \
    --preset default \
    -DBUILD_CLIENT=off \
    -DBUILD_SERVER=on

# Build the project
RUN cmake --build build -j$(nproc --all)

ENV PORT=4242

CMD ["bash", "-c", "stdbuf -o0 ./build/source/rtype/server/r-type_server -p $PORT -c ./assets/configs/server.json"]
