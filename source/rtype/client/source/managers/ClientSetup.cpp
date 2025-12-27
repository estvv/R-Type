/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientSetup
*/

#include "managers/ClientSetup.hpp"

namespace client::managers
{
    auto setupComponents(const std::shared_ptr<game::core::GameEngine> &engine) -> void
    {
        client::managers::bindClientComponents(engine->getFactory());
        engine->getEngine()->registerComponent<ClientDriver>();
    }

    auto setupSystems(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ClientHandler> &handler,
                      const std::shared_ptr<graphic::raylib::RaylibWrapper> &wrapper) -> void
    {
        auto receiveSystem = ClientReceiveSystem(handler);

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_DISCONNECT, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkDisconnectEvent>(rtype::network::unpackNetworkDisconnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_PING, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkPingEvent>(rtype::network::unpackNetworkPingEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_PONG, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkPongEvent>(rtype::network::unpackNetworkPongEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_AVAILABLE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyAvailableEvent>(rtype::network::unpackLobbyAvailableEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_LEAVE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyLeaveEvent>(rtype::network::unpackLobbyLeaveEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_KICK, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyKickEvent>(rtype::network::unpackLobbyKickEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_PLAYER_JOINED, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyPlayerJoinedEvent>(rtype::network::unpackLobbyPlayerJoinedEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_PLAYER_LEFT, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyPlayerJoinedEvent>(rtype::network::unpackLobbyPlayerJoinedEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_READY, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyReadyEvent>(rtype::network::unpackLobbyReadyEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_MESSAGE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyMessageEvent>(rtype::network::unpackLobbyMessageEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::GAME_START, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::GameStartEvent>(rtype::network::unpackGameStartEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::GAME_UPDATE_METADATA, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::GameUpdateMetadataEvent>(rtype::network::unpackGameUpdateMetadataEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::GAME_FINISHED, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::GameFinishedEvent>(rtype::network::unpackGameFinishedEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::ENTITY_SPAWN, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::EntitySpawnEvent>(rtype::network::unpackEntitySpawnEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::ENTITY_KILL, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::EntityKillEvent>(rtype::network::unpackEntityKillEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::ENTITY_MOVE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::EntityMoveEvent>(rtype::network::unpackEntityMoveEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::ENTITY_COLLISION, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::EntityCollisionEvent>(rtype::network::unpackEntityCollisionEvent(data));
        });

        engine->getEngine()->addSystem<ClientDriver>(receiveSystem);

        // engine->addSystem<rtype::components::Controllable, game::components::NetworkID>(this->_setupKeybinds(engine->getEventManager()));
        engine->addSystem<rtype::components::Position, rtype::components::Velocity, rtype::components::Type>(rtype::systems::MovementSystem());
        engine->addSystem<rtype::components::Position, graphic::components::Drawable, graphic::components::Text, graphic::components::Camera, game::components::Scale>(
            client::systems::RenderingSystem(wrapper));
        engine->addSystem<rtype::components::Position, rtype::components::Collider, game::components::NetworkID, game::components::Scale>(rtype::systems::CollisionSystem(*engine->getEngine()));
        engine->addSystem<ClientDriver>(receiveSystem);
    }

    auto setupSubscribers(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ClientHandler> &handler, uint32_t &clientId, bool &isRunning) -> void
    {
        engine->getEngine()->subscribe<rtype::events::NetworkConnectEvent>([engine, handler](const rtype::events::NetworkConnectEvent &event) -> void {
            client::logic::onNetworkConnect(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkConnectAckEvent>([&clientId, handler](const rtype::events::NetworkConnectAckEvent &event) -> void {
            clientId = event.getNetworkId();
            client::logic::onNetworkConnectAck(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkDisconnectEvent>([&isRunning, engine, handler](const rtype::events::NetworkDisconnectEvent &event) -> void {
            auto closeCallback = [&isRunning]() -> void {
                isRunning = false;
            };
            client::logic::onNetworkDisconnect(handler, event, closeCallback);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkPingEvent>([engine, handler](const rtype::events::NetworkPingEvent &event) -> void {
            client::logic::onNetworkPing(*engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkPongEvent>([handler](const rtype::events::NetworkPongEvent &event) -> void {
            client::logic::onNetworkPong(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyAvailableEvent>([engine](const rtype::events::LobbyAvailableEvent &event) -> void {
            client::logic::onLobbyAvailable(event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyCreateEvent>([engine, handler](const rtype::events::LobbyCreateEvent &event) -> void {
            client::logic::onLobbyCreate(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyCreateAckEvent>([handler](const rtype::events::LobbyCreateAckEvent &event) -> void {
            client::logic::onLobbyCreateAck(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyDeleteEvent>([engine, handler](const rtype::events::LobbyDeleteEvent &event) -> void {
            client::logic::onLobbyDelete(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyJoinEvent>([engine, handler](const rtype::events::LobbyJoinEvent &event) -> void {
            client::logic::onLobbyJoin(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyJoinAckEvent>([handler](const rtype::events::LobbyJoinAckEvent &event) -> void {
            client::logic::onLobbyJoinAck(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyLeaveEvent>([engine, handler](const rtype::events::LobbyLeaveEvent &event) -> void {
            client::logic::onLobbyLeave(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyPlayerJoinedEvent>([engine, handler](const rtype::events::LobbyPlayerJoinedEvent &event) -> void {
            client::logic::onLobbyPlayerJoined(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyPlayerLeftEvent>([engine, handler](const rtype::events::LobbyPlayerLeftEvent &event) -> void {
            client::logic::onLobbyPlayerLeft(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyReadyEvent>([engine, handler](const rtype::events::LobbyReadyEvent &event) -> void {
            client::logic::onLobbyReady(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyMessageEvent>([engine, handler](const rtype::events::LobbyMessageEvent &event) -> void {
            client::logic::onLobbyMessage(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameStartEvent>([engine, handler](const rtype::events::GameStartEvent &event) -> void {
            client::logic::onGameStart(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameUpdateMetadataEvent>([engine, handler](const rtype::events::GameUpdateMetadataEvent &event) -> void {
            client::logic::onGameUpdateMetadata(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameClientActionEvent>([engine, handler](const rtype::events::GameClientActionEvent &event) -> void {
            client::logic::onGameClientAction(*engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameFinishedEvent>([engine, handler](const rtype::events::GameFinishedEvent &event) -> void {
            client::logic::onGameFinished(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntitySpawnEvent>([engine, &clientId](const rtype::events::EntitySpawnEvent &event) -> void {
            client::logic::onEntitySpawn(*engine, event, clientId);
        });

        engine->getEngine()->subscribe<rtype::events::EntityKillEvent>([engine](const rtype::events::EntityKillEvent &event) -> void {
            client::logic::onEntityKill(*engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityMoveEvent>([engine](const rtype::events::EntityMoveEvent &event) -> void {
            client::logic::onEntityMove(*engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityCollisionEvent>([engine](const rtype::events::EntityCollisionEvent &event) -> void {
            client::logic::onEntityCollision(*engine, event);
        });
    }
}
