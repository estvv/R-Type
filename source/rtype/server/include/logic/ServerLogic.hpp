/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ServerLogic
*/

#pragma once

#include <atomic>
#include <cstdint>
#include <string>
#include <vector>

#include "logger/Logger.hpp"

#include "components/AIPattern.hpp"
#include "components/Damage.hpp"
#include "components/Life.hpp"
#include "components/PowerUp.hpp"
#include "components/Range.hpp"
#include "components/Rate.hpp"
#include "components/Speed.hpp"
#include "components/Weapon.hpp"

#include "core/GameEngine.hpp"
#include "network/handlers/ServerHandler.hpp"

#include "logic/RTypeLogic.hpp"
#include "protocol/ServerProtocol.hpp"

#include "events/Events.hpp"

#include "managers/Lobby.hpp"
#include "managers/LobbyManager.hpp"
#include "managers/SceneManager.hpp"

namespace server::logic
{
    using Handler = game::network::handlers::ServerHandler;

    /**
     * @brief The maximum delta time allowed for a single client input packet to prevent speed hacking
     */
    constexpr float MAX_DT_THRESHOLD = 0.1F;

    /**
     * @brief Return next network id
     *
     * @return network id
     */
    auto getNextNetworkId(void) -> uint32_t;

    /**
     * @brief Spawn setup entities from configuration
     *
     * @param eventManager The event manager
     * @param spawnsConfig The spawns configuration
     */
    auto spawnSetupEntities(const std::shared_ptr<engine::managers::EventManager> &eventManager, const engine::config::JsonObject &spawnsConfig) -> void;

    /**
     * @brief Set the player name for a given network ID
     *
     * @param networkId The network ID
     * @param name The player name
     */
    auto setPlayerName(uint32_t networkId, const std::string &name) -> void;

    /**
     * @brief Get the player name for a given network ID
     *
     * @param networkId The network ID
     * @return The player name
     */
    auto getPlayerName(uint32_t networkId) -> std::string;

    /**
     * @brief Spawn a network entity based on spawn entry configuration
     *
     * @param eventManager The event manager
     * @param spawnEntry The spawn entry configuration
     * @param networkId The network ID to assign to the spawned entity
     */
    auto spawnNetworkEntity(const std::shared_ptr<engine::managers::EventManager> &eventManager, const engine::config::JsonObject &spawnEntry, uint32_t networkId) -> void;

    /**
     * @brief Handle a NETWORK_CONNECT event
     *
     * @param handler The server handler
     * @param event The NetworkConnectEvent
     */
    auto onNetworkConnect(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::NetworkConnectEvent &event) -> void;

    /**
     * @brief Handle a NETWORK_CONNECT_ACK event
     *
     * @param handler The server handler
     * @param event The NetworkConnectAckEvent
     */
    auto onNetworkConnectAck(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectAckEvent &event) -> void;

    /**
     * @brief Handle a NETWORK_DISCONNECT event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The NetworkDisconnectEvent
     * @param lobbyManager The lobby manager
     */
    auto onNetworkDisconnect(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::NetworkDisconnectEvent &event,
                             const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void;

    /**
     * @brief Handle a NETWORK_PING event
     *
     * @param engine The game engine
     * @param event The NetworkPingEvent
     */
    auto onNetworkPing(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPingEvent &event) -> void;

    /**
     * @brief Handle a NETWORK_PONG event
     *
     * @param handler The server handler
     * @param event The NetworkPongEvent
     */
    auto onNetworkPong(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPongEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_FETCH event
     *
     * @param engine The game engine
     * @param event The LobbyFetchEvent
     */
    auto onLobbyFetch(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyFetchEvent &event,
                      const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void;

    /**
     * @brief Handle a LOBBY_DATA event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyDataEvent
     */
    auto onLobbyData(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyDataEvent &event) -> void;

    /**
     * @brief Handle a LEADERBOARD_FETCH event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LeaderboardFetchEvent
     * @param database The server database
     */
    auto onLeaderboardFetch(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LeaderboardFetchEvent &event,
                            const std::shared_ptr<server::managers::ServerDatabase> &database) -> void;

    /**
     * @brief Handle a LEADERBOARD_DATA event
     *
     * @param handler The server handler
     * @param event The LeaderboardDataEvent
     */
    auto onLeaderboardData(const std::shared_ptr<Handler> &handler, const rtype::events::LeaderboardDataEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_CREATE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyCreateEvent
     * @param lobbyManager The lobby manager
     */
    auto onLobbyCreate(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateEvent &event,
                       const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void;

    /**
     * @brief Handle a LOBBY_CREATE_ACK event
     *
     * @param handler The server handler
     * @param event The LobbyCreateAckEvent
     */
    auto onLobbyCreateAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateAckEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_DELETE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyDeleteEvent
     * @param lobbyManager The lobby manager
     */
    auto onLobbyDelete(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyDeleteEvent &event,
                       const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void;

    /**
     * @brief Handle a LOBBY_JOIN event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyJoinEvent
     */
    auto onLobbyJoin(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinEvent &event,
                     const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void;

    /**
     * @brief Handle a LOBBY_JOIN_ACK event
     *
     * @param handler The server handler
     * @param event The LobbyJoinAckEvent
     */
    auto onLobbyJoinAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinAckEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_LEAVE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyLeaveEvent
     */
    auto onLobbyLeave(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyLeaveEvent &event,
                      const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void;

    /**
     * @brief Handle a LOBBY_PLAYER event
     *
     * @param handler The server handler
     * @param event The LobbyPlayerEvent
     */
    auto onLobbyPlayer(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyPlayerEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_READY event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyReadyEvent
     */
    auto onLobbyReady(const std::shared_ptr<game::core::GameEngine> &, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyReadyEvent &event,
                      const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void;

    /**
     * @brief Handle a LOBBY_MESSAGE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The LobbyMessageEvent
     * @param lobbyManager The lobby manager
     */
    auto onLobbyMessage(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyMessageEvent &event,
                        const std::shared_ptr<server::managers::LobbyManager> &lobbyManager) -> void;

    /**
     * @brief Handle a GAME_START event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The GameStartEvent
     */
    auto onGameStart(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameStartEvent &event) -> void;

    /**
     * @brief Handle the Game Assign Id Event
     *
     * @param engine The Game Engine
     * @param handler The Network Handler
     * @param event The GameAssignIdEvent
     */
    auto onGameAssignId(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameAssignIdEvent &event) -> void;

    /**
     * @brief Handle the Game Update Metadata Event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The GameUpdateMetadataEvent
     */
    auto onGameUpdateMetadata(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameUpdateMetadataEvent &event) -> void;

    /**
     * @brief Handle a CLIENT_ACTION event
     *
     * @param engine The game engine
     * @param event The InputEvent
     */
    auto onGameClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameClientActionEvent &event) -> void;

    /**
     * @brief Handle the GameUpdateScrollEvent
     *
     * @param engine The game engine
     * @param server The server network handler
     * @param event The event
     */
    auto onGameUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ServerHandler> &handler,
                            const rtype::events::GameUpdateScrollEvent &event) -> void;

    /**
     * @brief Handle a CLIENT_ACTION event for Shooting
     *
     * @param engine The game engine
     * @param event The GameClientActionEvent
     */
    auto onShootClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameClientActionEvent &event) -> void;

    /**
     * @brief Handle a GAME_FINISHED event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The GameFinishedEvent
     */
    auto onGameFinished(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const std::shared_ptr<rtype::managers::SceneManager> &sceneManager,
                        const rtype::events::GameFinishedEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_SPAWN event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntitySpawnEvent
     */
    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntitySpawnEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_COLLISION event
     *
     * @param engine The game engine
     * @param event The EntityCollisionEvent
     */
    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityCollisionEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_KILL event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntityKillEvent
     */
    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityKillEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_POSITION event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntityUpdatePositionEvent
     */
    auto onEntityUpdatePosition(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdatePositionEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_VELOCITY event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntityUpdateVelocityEvent
     */
    auto onEntityUpdateVelocity(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdateVelocityEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_RECTANGLE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntityUpdateRectangleEvent
     */
    auto onEntityUpdateRectangle(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdateRectangleEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_SCROLL event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntityUpdateScrollEvent
     */
    auto onEntityUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdateScrollEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_STATE event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The EntityUpdateStateEvent
     */
    auto onEntityUpdateState(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::EntityUpdateStateEvent &event) -> void;

    /**
     * @brief Handle a DEV_DIRECT_CONNECT event
     *
     * @param engine The game engine
     * @param handler The server handler
     * @param event The DevDirectConnectEvent
     */
    auto onDevDirectConnect(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::DevDirectConnectEvent &event,
                            const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void;
}
