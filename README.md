# R-Type

![C++](https://img.shields.io/badge/language-C%2B%2B20-blue.svg)
![Build](https://img.shields.io/badge/build-CMake-brightgreen)
![License](https://img.shields.io/badge/license-MIT-green)

A modern, cross-platform implementation of the classic R-Type arcade shooter, built from scratch using C++20. This project features a custom Entity Component System (ECS), a Quake-style reliable UDP network protocol, and data-driven game logic.

> **Full Documentation**: [R-Type GitBook](https://r-type-docs.gitbook.io/r-type/)

## Key Features

*   **Custom ECS Engine**: High-performance Entity Component System handling all game logic, physics, and state management.
*   **Quake-Like Networking**:
    *   **Reliable UDP**: Implements a reliability layer inspired by the Quake network model, featuring Sequence IDs, ACKs, and a 32-bit ACK bitfield for packet history.
    *   **Packet Fragmentation & Compression**: Efficient data transmission using LZ4 compression.
    *   **Lobby System**: Supports multi-instance games, persistent lobbies, and dynamic player management.
    *   **Authoritative Server**: The server maintains the master game state, ensuring fairness and consistency.
*   **Cross-Platform Rendering**: Powered by Raylib, ensuring smooth performance on Linux, Windows, and macOS.
*   **Data-Driven Design**:
    *   Entities, scenes, and configurations are defined in JSON, allowing rapid content iteration.
    *   **SQLite Database**: Stores player statistics (wins, losses, accuracy) and global leaderboards.

## Architecture Overview

### Network Protocol
The game uses a custom binary protocol over UDP, optimized for real-time responsiveness.

*   **Header Size**: 22 Bytes
*   **Reliability Mechanism**:
    *   Every packet contains a Sequence ID (monotonic increasing).
    *   Every packet contains an Ack ID (last received packet) and an Ack Bitfield (history of last 32 received packets).
    *   This allows the sender to detect packet loss and retransmit critical data (like Game Start or Entity Spawns) without the overhead of TCP.
*   **Flow Control**: RTT (Round Trip Time) is continuously estimated to adjust retransmission timeouts dynamically.

### Directory Structure
```
R-Type/
├── source/
│   ├── engines/
│   │   ├── engine/       # Core ECS Framework (Registry, SparseArray, Components)
│   │   ├── game/         # Network Engine (ReliabilityLayer, Packet, Handlers)
│   │   └── graphic/      # Rendering Engine (Raylib wrapper, Input, Audio)
│   ├── rtype/
│   │   ├── client/       # Client Application & Logic
│   │   ├── server/       # Server Application, Database & Game Loop
│   │   └── rtype/        # Shared Game Logic (Components, Systems, Events)
├── config/
│   ├── game/             # Entity Templates (rtype.json)
│   ├── scenes/           # Menu and Map configurations
│   ├── client-config.json # Client main configuration
│   └── server-config.json # Server main configuration
├── assets/
│   ├── sounds/           # Audio assets (mp3)
│   └── sprites/          # Visual assets (png)
├── tools/
│   └── map-editor/       # External Map Editor Tool
└── tests/                # Unit Tests (GTest)
```

### Key Components

#### Engine Layer
- **ECS Registry** : Manages entities, components, and systems
- **SparseArray** : Efficient component storage
- **Configuration Parser** : Loads entity templates from JSON
- **Component Factory** : Creates components dynamically from configuration

#### Game Layer
- **Game Engine** : Orchestrates ECS and template management
- **Network Handlers** : Client/Server UDP communication
- **Network Packets** : Protocol message serialization

#### Graphics Layer
- **Input System** : Keyboard/mouse input handling
- **Rendering System** : Entity rendering with textures and layers
- **Raylib Wrapper** : Cross-platform graphics abstraction
- **Asset Loader** : Sprite texture management

#### Game Logic
- **Events** : Game events (PING, PONG, SPAWN_ENTITY, SHOOT)
- **Protocol** : Network message handling and packing/unpacking
- **Logic** : Authoritative game logic (entity spawning, physics)
- **Components** : Game-specific components (Position, Velocity, Controllable, etc.)

## Controls

- **Arrow Keys / ZQSD** : Move player ship
- **SPACE** : Fire missiles
- **ESC** : Exit game

## Network Protocol

The game uses a custom UDP protocol with the following operations:

| OpCode | Name | Direction | Purpose |
|--------|------|-----------|---------|
| 0x01 | CONNECT | Client → Server | Initial connection |
| 0x02 | CONNECT_ACK | Server → Client | Connection acknowledgment |
| 0x03 | DISCONNECT | Bidirectional | Disconnect notification |
| 0x04 | PING | Client → Server | Latency check |
| 0x05 | PONG | Server → Client | Latency response |
| 0x06 | SPAWN_ENTITY | Server → Client | Create entity on clients |
| 0x07 | SHOOT | Client → Server | Missile fire request |

### Network Flow Example: Missile Spawning

```
Client 1 (SPACE pressed)
  ↓ (local render)
InputSystem spawns missile locally
  ↓
Publishes ShootRequestEvent
  ↓
ClientApplication → handleSendShoot()
  ↓
Sends OpCode::SHOOT to server
  ↓
Server receives SHOOT
  ↓
Unpacks position (x, y)
  ↓
Creates SpawnEvent(networkID, missileTemplateID, x, y)
  ↓
logicSpawnEntity() spawns missile on server
  ↓
Broadcasts OpCode::SPAWN_ENTITY to all clients
  ↓
Client 1 & Client 2 receive
  ↓
logicSpawnEntity() spawns missile on each client (authoritative)
  ↓
RenderingSystem displays missile on all clients
```

## Configuration Files

### rtype.json
Defines entity templates (BACKGROUND, PLAYER, MISSILE) with:
- Component data (position, velocity, collider, etc.)
- Entity ID (used for network synchronization)

### client.json
Client-specific configuration:
- Sprite asset mappings (key → file path)
- Rendering overrides
- UI spawns

### server.json
Server configuration:
- Network settings (host, port)
- Game configuration reference
- Entity spawns

## Game Entities

### BACKGROUND
- **ID** : 0
- **Components** : Position, Velocity, ParallaxLayer
- **Role** : Scrolling background (visual only)

### PLAYER
- **ID** : 1
- **Components** : Position, Velocity, Collider, Controllable, NetworkID
- **Role** : Player-controlled ship

### MISSILE
- **ID** : 2
- **Components** : Position, Velocity, Collider, Animation, NetworkID
- **Role** : Projectile fired by player

## Development Workflow

### Code Quality

Run linter (clang-tidy):
```sh
cd build
cmake --build . --target linter
```

Run formatter (clang-format):
```sh
cd build
cmake --build . --target format
```

### Debug Build

```sh
cmake .. -DCMAKE_BUILD_TYPE=Debug -DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --parallel
```

## Architecture Highlights

### Event-Driven Design
- Entities publish events (ShootRequestEvent, SpawnEvent, PingEvent, etc.)
- Subscribers react to events (network transmission, local logic, rendering)
- Decouples game logic from network communication

### Authoritative Server Model
- Server is the source of truth for game state
- Clients render immediately for responsiveness
- Server validates and broadcasts state to all players
- Prevents cheating and keeps players synchronized

### Modular Networking
- Packet serialization/deserialization abstraction
- Opcode-based handler routing
- Generic pack/unpack functions for each event type
- Easy to add new network messages

### Flexible Configuration
- JSON-based entity templates
- Component factory dynamically creates components
- Entity builders construct entities from templates
- No code changes needed to add new entity types or components

## Future Enhancements

- Player accounts and authentication
- Persistent game state (database)
- More enemy types and boss encounters
- Sound effects and music
- Mobile platform support
- Server-side physics optimization
- Client-side input prediction
- Leaderboard system
- Power-ups and special weapons

## Dependencies

The project uses the following libraries managed via vcpkg:

*   **Asio**: Asynchronous networking and I/O.
*   **Raylib**: Cross-platform graphics, audio, and input.
*   **nlohmann-json**: Modern JSON for C++.
*   **LZ4**: Extremely fast compression algorithm.
*   **SQLite3**: Self-contained SQL database engine.
*   **GLFW3**: Windowing and input handling (Raylib dependency).
*   **GTest**: Google's C++ test framework.

## Build & Run

### Prerequisites
*   **C++ Compiler**: GCC 10+, Clang 10+, or MSVC 2019+ (C++20 support required)
*   **CMake**: 3.10 or newer
*   **Git**: To handle submodules

### Installation

1.  **Clone & Setup Dependencies**
    The project uses vcpkg as a submodule for dependency management.
    ```bash
    git clone --recursive <repository-url>
    cd R-Type
    # If already cloned without --recursive:
    # git submodule update --init --recursive
    
    ./vcpkg/bootstrap-vcpkg.sh  # (or .bat on Windows)
    ```

2.  **Build Project**
    ```bash
    cmake -B build -S . -DCMAKE_TOOLCHAIN_FILE=./vcpkg/scripts/buildsystems/vcpkg.cmake
    cmake --build build --parallel
    ```

### Usage

**Start the Server:**
The server handles game sessions, database connections, and lobbies.
```bash
./build/source/rtype/server/r-type_server -p 4242 -c config/server-config.json
```

**Start the Client:**
Connects to the server to join lobbies and play.
```bash
./build/source/rtype/client/r-type_client -h 127.0.0.1 -p 4242 -c config/client-config.json
```

## Controls (Default)

The default configuration is optimized for ZQSD (AZERTY) layouts but can be remapped in config/client-config.json.

*   **Move Up**: Z
*   **Move Left**: Q
*   **Move Down**: S
*   **Move Right**: D
*   **Shoot**: Space
*   **Exit**: ESC

## Testing

To build and run the unit tests:

```bash
cmake -B build_tests -DBUILD_TESTS=ON -DCMAKE_BUILD_TYPE=Debug .
cmake --build build_tests
cd build_tests && ctest --output-on-failure
```

## How to Contribute

1.  **Always create your feature branch from `develop`.**
2.  **Follow the coding standards**:
    *   Use trailing return types for all functions (`auto func() -> void`).
    *   Prefix private members with an underscore (e.g., `_myMember`).
    *   Adhere to the project's namespace and directory structure.
3.  **Ensure code quality before pushing**:
    *   Format your code using the provided `.clang-format`.
    *   Run `clang-tidy` to check for linting errors.
    *   Add unit tests for any new logic in the `tests/` directory and ensure they pass.
4.  **Submit a Pull Request** to the `develop` branch. PRs will trigger CI checks for formatting, linting, and tests.

## Authors

Project developed by the R-Type Team at EPITECH.

## License

This project is licensed under the [MIT License](LICENSE).
