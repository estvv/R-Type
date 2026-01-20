/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientSetup
*/

#include "managers/ClientSetup.hpp"

namespace client::managers
{
    auto setup(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<graphic::library::IRender> &graphics, const std::shared_ptr<graphic::library::IInput> &input,
               const engine::config::JsonObject &clientConfig) -> void
    {
        client::managers::bindClientComponents(engine->getComponentFactory());
        client::managers::bindClientSystems(engine->getSystemFactory(), graphics, input, clientConfig);

        engine->getEngine()->registerComponent<ClientDriver>();
    }

    auto setupNetworkSystems(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ClientHandler> &handler) -> void
    {
        auto receiveSystem = ClientReceiveSystem(handler);

        receiveSystem.setAckOpCode(rtype::protocol::OpCode::NETWORK_ALIVE);

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_DISCONNECT, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkDisconnectEvent>(rtype::network::unpackNetworkDisconnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_PING, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkPingEvent>(rtype::network::unpackNetworkPingEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_CONNECT_ACK, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkConnectAckEvent>(rtype::network::unpackNetworkConnectAckEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_PONG, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkPongEvent>(rtype::network::unpackNetworkPongEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_DATA, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyDataEvent>(rtype::network::unpackLobbyDataEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LEADERBOARD_DATA, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LeaderboardDataEvent>(rtype::network::unpackLeaderboardDataEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_CREATE_ACK, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyCreateAckEvent>(rtype::network::unpackLobbyCreateAckEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_JOIN_ACK, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyJoinAckEvent>(rtype::network::unpackLobbyJoinAckEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_LEAVE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyLeaveEvent>(rtype::network::unpackLobbyLeaveEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_KICK, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyKickEvent>(rtype::network::unpackLobbyKickEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_PLAYER, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyPlayerEvent>(rtype::network::unpackLobbyPlayerEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_READY, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyReadyEvent>(rtype::network::unpackLobbyReadyEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_MESSAGE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyMessageEvent>(rtype::network::unpackLobbyMessageEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::GAME_ASSIGN_ID, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::GameAssignIdEvent>(rtype::network::unpackGameAssignIdEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::GAME_START, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::GameStartEvent>(rtype::network::unpackGameStartEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::GAME_UPDATE_METADATA, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::GameUpdateMetadataEvent>(rtype::network::unpackGameUpdateMetadataEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::GAME_UPDATE_SCROLL, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::GameUpdateScrollEvent>(rtype::network::unpackGameUpdateScrollEvent(data));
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

        receiveSystem.setHandler(rtype::protocol::OpCode::ENTITY_COLLISION, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::EntityCollisionEvent>(rtype::network::unpackEntityCollisionEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::ENTITY_UPDATE_POSITION, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::EntityUpdatePositionEvent>(rtype::network::unpackEntityUpdatePositionEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::ENTITY_UPDATE_RECTANGLE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::EntityUpdateRectangleEvent>(rtype::network::unpackEntityUpdateRectangleEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::ENTITY_UPDATE_VELOCITY, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::EntityUpdateVelocityEvent>(rtype::network::unpackEntityUpdateVelocityEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::ENTITY_UPDATE_STATE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::EntityUpdateStateEvent>(rtype::network::unpackEntityUpdateStateEvent(data));
        });

        engine->addSystem<ClientDriver>(receiveSystem, true);
    }

    auto setupSubscribers(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ClientHandler> &handler,
                          const std::shared_ptr<rtype::managers::SceneManager> &sceneManager, const std::shared_ptr<graphic::library::IAudio> &audio) -> void
    {
        static auto predictionSystem = std::make_shared<client::systems::ClientPredictionSystem>(engine->getEngine()->getEventManager());

        engine->getEngine()->subscribe<rtype::events::NetworkConnectEvent>([engine, handler](const rtype::events::NetworkConnectEvent &event) -> void {
            client::logic::onNetworkConnect(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkDisconnectEvent>([engine, handler](const rtype::events::NetworkDisconnectEvent &event) -> void {
            client::logic::onNetworkDisconnect(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkPingEvent>([engine, handler](const rtype::events::NetworkPingEvent &event) -> void {
            client::logic::onNetworkPing(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkPongEvent>([handler](const rtype::events::NetworkPongEvent &event) -> void {
            client::logic::onNetworkPong(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyFetchEvent>([engine, handler](const rtype::events::LobbyFetchEvent &event) -> void {
            client::logic::onLobbyFetch(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyDataEvent>([engine](const rtype::events::LobbyDataEvent &event) -> void {
            client::logic::onLobbyData(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::LeaderboardFetchEvent>([handler](const rtype::events::LeaderboardFetchEvent &event) -> void {
            client::logic::onLeaderboardFetch(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LeaderboardDataEvent>([engine](const rtype::events::LeaderboardDataEvent &event) -> void {
            client::logic::onLeaderboardData(engine, event);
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

        engine->getEngine()->subscribe<rtype::events::LobbyJoinAckEvent>([engine, handler, sceneManager](const rtype::events::LobbyJoinAckEvent &event) -> void {
            client::logic::onLobbyJoinAck(engine, handler, event, sceneManager);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyLeaveEvent>([engine, handler](const rtype::events::LobbyLeaveEvent &event) -> void {
            client::logic::onLobbyLeave(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyPlayerEvent>([engine](const rtype::events::LobbyPlayerEvent &event) -> void {
            client::logic::onLobbyPlayer(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyReadyEvent>([engine, handler](const rtype::events::LobbyReadyEvent &event) -> void {
            client::logic::onLobbyReady(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyMessageEvent>([engine, handler](const rtype::events::LobbyMessageEvent &event) -> void {
            client::logic::onLobbyMessage(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameAssignIdEvent>([](const rtype::events::GameAssignIdEvent &event) -> void {
            client::logic::onGameAssignId(event);
        });

        engine->getEngine()->subscribe<rtype::events::GameStartEvent>([sceneManager](const rtype::events::GameStartEvent &event) -> void {
            predictionSystem->resetState();
            client::logic::onGameStart(event, sceneManager);
        });

        engine->getEngine()->subscribe<rtype::events::GameUpdateMetadataEvent>([engine](const rtype::events::GameUpdateMetadataEvent &event) -> void {
            client::logic::onGameUpdateMetadata(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameUpdateScrollEvent>([engine](const rtype::events::GameUpdateScrollEvent &event) -> void {
            client::logic::onGameUpdateScroll(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameClientActionEvent>([engine, handler](const rtype::events::GameClientActionEvent &event) -> void {
            client::logic::onGameClientAction(engine, handler, event);
            predictionSystem->onGameClientAction(event);
        });

        engine->getEngine()->subscribe<rtype::events::GameFinishedEvent>([engine, sceneManager](const rtype::events::GameFinishedEvent &event) -> void {
            predictionSystem->resetState();
            client::logic::onGameFinished(engine, sceneManager, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityKillEvent>([engine](const rtype::events::EntityKillEvent &event) -> void {
            client::logic::onEntityKill(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdatePositionEvent>([engine](const rtype::events::EntityUpdatePositionEvent &event) -> void {
            client::logic::onEntityUpdatePosition(engine, event);
            predictionSystem->onEntityUpdatePosition(event, engine);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdateVelocityEvent>([engine](const rtype::events::EntityUpdateVelocityEvent &event) -> void {
            client::logic::onEntityUpdateVelocity(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityCollisionEvent>([engine](const rtype::events::EntityCollisionEvent &event) -> void {
            client::logic::onEntityCollision(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdateRectangleEvent>([engine](const rtype::events::EntityUpdateRectangleEvent &event) -> void {
            client::logic::onEntityUpdateRectangle(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdateScrollEvent>([engine](const rtype::events::EntityUpdateScrollEvent &event) -> void {
            client::logic::onEntityUpdateScroll(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdateStateEvent>([engine](const rtype::events::EntityUpdateStateEvent &event) -> void {
            client::logic::onEntityUpdateState(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::UIActionEvent>([engine, handler, sceneManager](const rtype::events::UIActionEvent &event) -> void {
            client::logic::onUIAction(engine, handler, sceneManager, event);
        });

        engine->getEngine()->subscribe<rtype::events::DevDirectConnectEvent>([engine, handler](const rtype::events::DevDirectConnectEvent &event) -> void {
            client::logic::onDevDirectConnect(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameSoundEvent>([audio](const rtype::events::GameSoundEvent &event) -> void {
            client::logic::onGameSound(audio, event);
        });
    }
}
