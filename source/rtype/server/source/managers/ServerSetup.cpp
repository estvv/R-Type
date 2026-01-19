/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerSetup
*/

#include "managers/ServerSetup.hpp"

namespace server::managers
{
    auto setup(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ServerHandler> &handler) -> void
    {
        server::managers::bindServerComponents(engine->getComponentFactory());
        server::managers::bindServerSystems(engine->getSystemFactory(), handler);

        engine->getEngine()->registerComponent<ServerDriver>();
        engine->getEngine()->registerComponent<rtype::components::PlayerStats>();
    }

    auto setupNetworkSystems(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ServerHandler> &handler,
                             const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void
    {
        auto receiveSystem = ServerReceiveSystem(handler);

        receiveSystem.setAckOpCode(rtype::protocol::OpCode::NETWORK_ALIVE);

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_CONNECT, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkConnectEvent>(rtype::network::unpackNetworkConnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_DISCONNECT, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkDisconnectEvent>(rtype::network::unpackNetworkDisconnectEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_PING, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkPingEvent>(rtype::network::unpackNetworkPingEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_PONG, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::NetworkPongEvent>(rtype::network::unpackNetworkPongEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::NETWORK_ALIVE, [](game::network::NetworkData &) -> void {
            // Keep-alive packet, no action needed
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_FETCH, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyFetchEvent>(rtype::network::unpackLobbyFetchEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_DATA, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyDataEvent>(rtype::network::unpackLobbyDataEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_CREATE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyCreateEvent>(rtype::network::unpackLobbyCreateEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_DELETE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyDeleteEvent>(rtype::network::unpackLobbyDeleteEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_JOIN, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyJoinEvent>(rtype::network::unpackLobbyJoinEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_LEAVE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyLeaveEvent>(rtype::network::unpackLobbyLeaveEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_KICK, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyKickEvent>(rtype::network::unpackLobbyKickEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_READY, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyReadyEvent>(rtype::network::unpackLobbyReadyEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LOBBY_MESSAGE, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LobbyMessageEvent>(rtype::network::unpackLobbyMessageEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::LEADERBOARD_FETCH, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::LeaderboardFetchEvent>(rtype::network::unpackLeaderboardFetchEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::GAME_CLIENT_ACTION, [engine, lobbyManager](game::network::NetworkData &data) -> void {
            if (lobbyManager) {
                auto lobby = lobbyManager->getLobbyByPlayer(data.getEndpoint());
                if (lobby && lobby->isGameRunning()) {
                    lobby->getNetworkHandler()->pushPacket(data);
                    return;
                }
            }
            engine->getEngine()->publish<rtype::events::GameClientActionEvent>(rtype::network::unpackGameClientActionEvent(data));
        });

        receiveSystem.setHandler(rtype::protocol::OpCode::DEV_DIRECT_CONNECT, [engine](game::network::NetworkData &data) -> void {
            engine->getEngine()->publish<rtype::events::DevDirectConnectEvent>(rtype::network::unpackDevDirectConnectEvent(data));
        });

        engine->getEngine()->addSystem<ServerDriver>(receiveSystem, true);

        auto reconciliationSystem = std::make_shared<server::systems::ServerReconciliationSystem>(engine->getEngine()->getEventManager());

        engine->getEngine()->addSystem<game::components::NetworkID, engine::components::Position>(
            [reconciliationSystem](engine::ecs::Registry &r, engine::ecs::SparseArray<game::components::NetworkID> &netIds, engine::ecs::SparseArray<engine::components::Position> &positions) -> void {
                (*reconciliationSystem)(r, netIds, positions);
            },
            true);

        engine->getEngine()->subscribe<rtype::events::GameClientActionEvent>([reconciliationSystem](const rtype::events::GameClientActionEvent &event) -> void {
            reconciliationSystem->onGameClientAction(event);
        });
    }

    auto setupSubscribers(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ServerHandler> &handler,
                          const std::shared_ptr<rtype::managers::SceneManager> &sceneManager, const std::shared_ptr<server::managers::LobbyManager> &lobbyManager,
                          const std::shared_ptr<server::managers::ServerDatabase> &database) -> void
    {
        auto statsSystem = std::make_shared<server::systems::StatsSystem>(engine->getEngine()->getEventManager());

        engine->getEngine()->subscribe<server::events::BulletFiredEvent>([statsSystem](const server::events::BulletFiredEvent &event) -> void {
            statsSystem->onBulletFired(event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityCollisionEvent>([statsSystem, engine](const rtype::events::EntityCollisionEvent &event) -> void {
            statsSystem->onEntityCollision(engine->getEngine()->getRegistry(), event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkConnectEvent>([engine](const rtype::events::NetworkConnectEvent &event) -> void {
            server::logic::onNetworkConnect(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkConnectAckEvent>([handler](const rtype::events::NetworkConnectAckEvent &event) -> void {
            server::logic::onNetworkConnectAck(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkDisconnectEvent>([engine, handler, lobbyManager](const rtype::events::NetworkDisconnectEvent &event) -> void {
            server::logic::onNetworkDisconnect(engine, handler, event, lobbyManager);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkPingEvent>([engine, handler](const rtype::events::NetworkPingEvent &event) -> void {
            server::logic::onNetworkPing(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::NetworkPongEvent>([handler](const rtype::events::NetworkPongEvent &event) -> void {
            server::logic::onNetworkPong(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyFetchEvent>([engine, handler, lobbyManager](const rtype::events::LobbyFetchEvent &event) -> void {
            server::logic::onLobbyFetch(engine, handler, event, lobbyManager);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyDataEvent>([handler](const rtype::events::LobbyDataEvent &event) -> void {
            server::logic::onLobbyData(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LeaderboardFetchEvent>([engine, handler, database](const rtype::events::LeaderboardFetchEvent &event) -> void {
            server::logic::onLeaderboardFetch(engine, handler, event, database);
        });

        engine->getEngine()->subscribe<rtype::events::LeaderboardDataEvent>([handler](const rtype::events::LeaderboardDataEvent &event) -> void {
            server::logic::onLeaderboardData(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyCreateEvent>([engine, handler, lobbyManager](const rtype::events::LobbyCreateEvent &event) -> void {
            server::logic::onLobbyCreate(engine, handler, event, lobbyManager);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyCreateAckEvent>([handler](const rtype::events::LobbyCreateAckEvent &event) -> void {
            server::logic::onLobbyCreateAck(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyDeleteEvent>([engine, handler, lobbyManager](const rtype::events::LobbyDeleteEvent &event) -> void {
            server::logic::onLobbyDelete(engine, handler, event, lobbyManager);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyJoinEvent>([engine, handler, lobbyManager](const rtype::events::LobbyJoinEvent &event) -> void {
            server::logic::onLobbyJoin(engine, handler, event, lobbyManager);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyJoinAckEvent>([handler](const rtype::events::LobbyJoinAckEvent &event) -> void {
            server::logic::onLobbyJoinAck(handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyLeaveEvent>([engine, handler, lobbyManager](const rtype::events::LobbyLeaveEvent &event) -> void {
            server::logic::onLobbyLeave(engine, handler, event, lobbyManager);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyPlayerEvent>([engine, handler](const rtype::events::LobbyPlayerEvent &event) -> void {
            server::logic::onLobbyPlayer(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyReadyEvent>([engine, handler, lobbyManager](const rtype::events::LobbyReadyEvent &event) -> void {
            server::logic::onLobbyReady(engine, handler, event, lobbyManager);
        });

        engine->getEngine()->subscribe<rtype::events::LobbyMessageEvent>([engine, handler, lobbyManager](const rtype::events::LobbyMessageEvent &event) -> void {
            server::logic::onLobbyMessage(engine, handler, event, lobbyManager);
        });

        engine->getEngine()->subscribe<rtype::events::GameAssignIdEvent>([engine, handler](const rtype::events::GameAssignIdEvent &event) -> void {
            server::logic::onGameAssignId(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameStartEvent>([engine, handler](const rtype::events::GameStartEvent &event) -> void {
            server::logic::onGameStart(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameUpdateMetadataEvent>([engine, handler](const rtype::events::GameUpdateMetadataEvent &event) -> void {
            server::logic::onGameUpdateMetadata(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameUpdateScrollEvent>([engine, handler](const rtype::events::GameUpdateScrollEvent &event) -> void {
            server::logic::onGameUpdateScroll(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameClientActionEvent>([engine](const rtype::events::GameClientActionEvent &event) -> void {
            server::logic::onGameClientAction(engine, event);
        });

        engine->getEngine()->subscribe<rtype::events::GameFinishedEvent>([engine, handler, sceneManager](const rtype::events::GameFinishedEvent &event) -> void {
            server::logic::onGameFinished(engine, handler, sceneManager, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntitySpawnEvent>([engine, handler](const rtype::events::EntitySpawnEvent &event) -> void {
            server::logic::onEntitySpawn(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityCollisionEvent>([engine, handler](const rtype::events::EntityCollisionEvent &event) -> void {
            server::logic::onEntityCollision(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityKillEvent>([engine, handler](const rtype::events::EntityKillEvent &event) -> void {
            server::logic::onEntityKill(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdatePositionEvent>([engine, handler](const rtype::events::EntityUpdatePositionEvent &event) -> void {
            server::logic::onEntityUpdatePosition(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdateVelocityEvent>([engine, handler](const rtype::events::EntityUpdateVelocityEvent &event) -> void {
            server::logic::onEntityUpdateVelocity(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdateRectangleEvent>([engine, handler](const rtype::events::EntityUpdateRectangleEvent &event) -> void {
            server::logic::onEntityUpdateRectangle(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdateScrollEvent>([engine, handler](const rtype::events::EntityUpdateScrollEvent &event) -> void {
            server::logic::onEntityUpdateScroll(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::EntityUpdateStateEvent>([engine, handler](const rtype::events::EntityUpdateStateEvent &event) -> void {
            server::logic::onEntityUpdateState(engine, handler, event);
        });

        engine->getEngine()->subscribe<rtype::events::DevDirectConnectEvent>([engine, handler, sceneManager](const rtype::events::DevDirectConnectEvent &event) -> void {
            server::logic::onDevDirectConnect(engine, handler, event, sceneManager);
        });
    }
}
