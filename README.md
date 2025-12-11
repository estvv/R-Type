# R-Type - Multiplayer Arcade Shooter

A modern C++ implementation of the classic arcade shooter R-Type, featuring a client-server architecture with multiplayer support, an Entity Component System (ECS) for game logic, and cross-platform rendering.

## Project Overview

R-Type is a horizontal-scrolling shoot-em-up game implemented with:
- **Custom ECS Framework** : Flexible entity-component-system engine for game objects and logic
- **Networking** : UDP-based client-server communication for multiplayer gameplay
- **Graphics Rendering** : Cross-platform rendering using Raylib
- **Configuration System** : JSON-based entity and component templates
- **Modular Architecture** : Separated concerns across engine, game, graphics, and application layers

## Prerequisites

- **C++20** compiler (GCC 10+, Clang 10+, or MSVC 2019+)
- **CMake** 3.10+
- **vcpkg** (for dependency management)
- **Raylib** (handled by vcpkg)
- **ASIO** (for networking; handled by vcpkg)

## Building the Project

### 1. Install Dependencies via vcpkg

```sh
cd vcpkg
./bootstrap-vcpkg.sh
./vcpkg install asio nlohmann-json raylib --triplet=x64-linux
cd ..
```

### 2. Configure and Build

```sh
mkdir build
cd build
cmake .. -DCMAKE_TOOLCHAIN_FILE=../vcpkg/scripts/buildsystems/vcpkg.cmake
cmake --build . --parallel
```

### 3. Run the Application

**Server** (runs on port 4242 by default):
```sh
./source/rtype/server/r-type_server -p 4242 -c ../assets/configs/server.json
```

**Client** (connects to server at localhost:4242):
```sh
./source/rtype/client/r-type_client -h 127.0.0.1 -p 4242 -c ../assets/configs/client.json
```

Launch multiple clients to test multiplayer functionality.

## Project Structure

```
R-Type/
├── source/
│   ├── engines/
│   │   ├── engine/          # Core ECS framework
│   │   ├── game/            # Game engine and networking abstractions
│   │   └── graphic/         # Rendering and input systems
│   ├── rtype/
│   │   ├── rtype/           # Shared game logic and events
│   │   ├── client/          # Client application (game client)
│   │   └── server/          # Server application (game server)
├── assets/
│   ├── configs/             # JSON configurations (entities, templates, sprites)
│   └── sprites/             # Game sprite assets
├── vcpkg/                   # Dependency manager
├── build/                   # Build output directory
├── CMakeLists.txt           # Main build configuration
└── README.md               # This file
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
- **Components** : Position, Velocity, Collider, Drawable, NetworkID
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

## Known Limitations

- Client endpoint port used as temporary networkID (should be replaced with proper player session mapping)
- Missile template ID hardcoded to 2 (should be configurable)
- No persistence or player authentication
- Single-threaded server (scales to small player counts)
- No client-side prediction or lag compensation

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

- **Raylib** : Graphics and windowing
- **ASIO** : Asynchronous I/O for networking
- **nlohmann/json** : JSON parsing
- **vcpkg** : Package management

## Contributing

1. Create a feature branch from develop
2. Make changes and test thoroughly
3. Run linter and formatter
4. Submit a pull request with detailed description

## License

This project is part of the EPITECH curriculum.

## Authors

Developed as a team project at EPITECH.

---

**Last Updated** : December 2025
**Project Status** : In Development
**Current Branch** : feat/client/graphic-missile (Missile Shooting System)
