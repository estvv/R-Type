# R-Type

![C++](https://img.shields.io/badge/language-C%2B%2B20-blue.svg)
![Build](https://img.shields.io/badge/build-CMake-brightgreen)
![License](https://img.shields.io/badge/license-MIT-green)

A modern, cross-platform implementation of the classic R-Type arcade shooter, built from scratch using C++20. This project features a custom Entity Component System (ECS), a reliable UDP-based network protocol for multiplayer support, and data-driven game logic.

> **Full Documentation**: [R-Type GitBook](https://rtype-lyon.gitbook.io/r-type-developer-doc)

## Key Features

*   **Custom ECS Engine**: High-performance Entity Component System handling all game logic, physics, and state management.
*   **Multiplayer Networking**:
    *   **Reliable UDP**: Implements a reliability layer inspired by the Quake network model, featuring Sequence IDs, ACKs, and a 32-bit ACK bitfield for packet history.
    *   **Packet Fragmentation & Compression**: Efficient data transmission using LZ4 compression.
    *   **Lobby System**: Supports multi-instance games, persistent lobbies, and dynamic player management.
    *   **Authoritative Server**: The server maintains the master game state, ensuring fairness and consistency.
*   **Cross-Platform Rendering**: Powered by **Raylib**, ensuring smooth performance on Linux, Windows, and macOS.
*   **Data-Driven Design**:
    *   Entities, scenes, and configurations are defined in JSON, allowing rapid content iteration.
    *   **SQLite Database**: Stores player statistics (wins, losses, accuracy) and global leaderboards.
*   **Developer Tools**:
    *   Map Editor (submodule)
    *   Debug mode with collision bounding boxes.

## Documentation

For deep technical details, please refer to our Developer Documentation:

*   [**Architecture Overview**](https://rtype-lyon.gitbook.io/r-type-developer-doc/system-architecture/architecture-overview): Understand the Core, Game, and Graphic engines.
*   [**Network Protocol**](https://rtype-lyon.gitbook.io/r-type-developer-doc/game-implementation/protocol-reference): Detailed reference of all OpCodes and packet structures.
*   [**Developer Guides**](https://rtype-lyon.gitbook.io/r-type-developer-doc/developer-guides/adding-new-entities): Learn how to add new entities, components, and systems.

## Directory Structure

```
R-Type/
├── source/
│   ├── engines/              # Core libraries (ECS, Network, Graphics)
│   └── rtype/                # Game logic (Client, Server, Shared)
├── config/
│   ├── game/                 # Entity templates (rtype.json)
│   ├── scenes/               # Scene definitions (maps, menus)
│   └── *.json                # Application configs
├── assets/                   # Binary assets (Sprites, Sounds)
├── tools/
│   └── map-editor/           # External Map Editor Tool
└── tests/                    # Unit Tests (GTest)
```

## Build & Run

### Prerequisites
*   **C++ Compiler**: GCC 10+, Clang 10+, or MSVC 2019+ (C++20 support required)
*   **CMake**: 3.10 or newer
*   **Git**: To handle submodules

### Installation

1.  **Clone & Setup Dependencies**
    The project uses `vcpkg` as a submodule for dependency management.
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
```bash
./build/source/rtype/server/r-type_server -p 4242 -c config/server-config.json
```

**Start the Client:**
```bash
./build/source/rtype/client/r-type_client -h 127.0.0.1 -p 4242 -c config/client-config.json
```

## Controls

The default configuration is optimized for **ZQSD** (AZERTY) layouts but can be remapped in `config/client-config.json`.

*   **Move Up**: Z
*   **Move Left**: Q
*   **Move Down**: S
*   **Move Right**: D
*   **Shoot**: Space
*   **Exit**: ESC

## Contributing

1.  **Fork the repository** and create your branch from `develop`.
2.  **Follow the coding standards**:
    *   Use trailing return types (`auto func() -> void`).
    *   Prefix private members with `_`.
3.  **Ensure code quality**:
    *   Run `clang-format` on your changes.
    *   Ensure all new features are covered by unit tests.
4.  **Submit a Pull Request**.

## Contributors

*   [**Achille**](https://github.com/0xsharkboy)
*   [**Antoine**](https://github.com/Antwooo)
*   [**Estève**](https://github.com/estvv)
*   [**Hugo**](https://github.com/chaipasdutou)
*   [**Milène**](https://github.com/m1lenee)

## License

This project is licensed under the [MIT License](LICENSE).
