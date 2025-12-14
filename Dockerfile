# Build stage
FROM debian:bookworm-slim AS builder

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
RUN cmake -B build -S . --preset default -DBUILD_CLIENT=off -DBUILD_SERVER=on
RUN cmake --build build -j$(nproc --all)

# Runtime stage
FROM alpine:3.19

WORKDIR /app

# Install runtime dependencies
RUN apk add --no-cache libstdc++ gcompat

# Copy the server binary and assets from the builder stage
COPY --from=builder /app/build/source/rtype/server/r-type_server ./r-type_server
COPY --from=builder /app/assets/configs ./assets/configs

ENV PORT=4242

CMD ["sh", "-c", "./r-type_server -p $PORT -c ./assets/configs/server.json"]
