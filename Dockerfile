# Build stage
FROM debian:bookworm-slim AS builder

WORKDIR /app

# Copy source files
COPY ./source /app/source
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
RUN cmake -B build -S . --preset default -DBUILD_CLIENT=off -DBUILD_SERVER=on
RUN cmake --build build --parallel

# Runtime stage
FROM debian:bookworm-slim

WORKDIR /app

COPY --from=builder /app/build/source/rtype/server/r-type_server /app/r-type_server
COPY --from=builder /app/build/source/rtype/rtype/librtype.so /app/librtype.so
COPY --from=builder /app/build/source/engines/game/libgame.so /app/libgame.so
COPY --from=builder /app/build/source/engines/engine/libengine.so /app/libengine.so
COPY ./config /app/config

ENV PORT=4242

ENV LD_LIBRARY_PATH=/app:$LD_LIBRARY_PATH

CMD ["sh", "-c", "stdbuf -oL -eL ./r-type_server -p $PORT -c ./config/server-config.json"]
