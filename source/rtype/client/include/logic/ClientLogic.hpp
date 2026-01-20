/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientLogic
*/

#pragma once

#include <fstream>
#include <nlohmann/json.hpp>

#include "logger/Logger.hpp"

#include "library/IAudio.hpp"

#include "core/GameEngine.hpp"
#include "managers/SceneManager.hpp"
#include "network/handlers/ClientHandler.hpp"

#include "logic/RTypeLogic.hpp"
#include "protocol/ClientProtocol.hpp"

#include "components/Animation.hpp"
#include "components/Clickable.hpp"
#include "components/Controllable.hpp"
#include "components/Hitbox.hpp"
#include "components/Latency.hpp"
#include "components/Layer.hpp"
#include "components/MenuID.hpp"
#include "components/PlayerStats.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Scroll.hpp"
#include "components/State.hpp"
#include "components/Text.hpp"
#include "components/TextInput.hpp"
#include "components/Viewport.hpp"

#include "ecs/Zipper.hpp"

#include "events/Events.hpp"

#include "enums/SoundType.hpp"

#include "utils/Format.hpp"
#include "utils/Keybinds.hpp"
#include "utils/Keyboard.hpp"

namespace client::logic
{
    using Handler = game::network::handlers::ClientHandler;

    /**
     * @brief Handle a NETWORK_CONNECT event
     *
     * @param handler The client handler
     * @param event The NetworkConnectEvent
     */
    auto onNetworkConnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectEvent &event) -> void;

    /**
     * @brief Handle the NetworkConnectAckEvent
     *
     * @param engine The GameEngine
     * @param handler The client handler
     * @param event The NetworkConnectAckEvent
     * @param sceneManager The SceneManager
     */
    auto onNetworkConnectAck(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::NetworkConnectAckEvent &event,
                             const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void;

    /**
     * @brief Handle a NETWORK_DISCONNECT event
     *
     * @param handler The client handler
     * @param event The NetworkDisconnectEvent
     */
    auto onNetworkDisconnect(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkDisconnectEvent &event) -> void;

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
     * @param event The PongEvent
     */
    auto onNetworkPong(const std::shared_ptr<Handler> &handler, const rtype::events::NetworkPongEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_FETCH event
     *
     * @param handler The client handler
     * @param event The LobbyFetchEvent
     */
    auto onLobbyFetch(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyFetchEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_DATA event
     *
     * @param handler The client handler
     * @param event The LobbyDataEvent
     */
    auto onLobbyData(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::LobbyDataEvent &event) -> void;

    /**
     * @brief Handle a LEADERBOARD_FETCH event
     *
     * @param handler The client handler
     * @param event The LeaderboardFetchEvent
     */
    auto onLeaderboardFetch(const std::shared_ptr<Handler> &handler, const rtype::events::LeaderboardFetchEvent &event) -> void;

    /**
     * @brief Handle a LEADERBOARD_DATA event
     *
     * @param engine The game engine
     * @param event The LeaderboardDataEvent
     */
    auto onLeaderboardData(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::LeaderboardDataEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_CREATE event
     *
     * @param handler The client handler
     * @param event The LobbyCreateEvent
     */
    auto onLobbyCreate(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_CREATE_ACK event
     *
     * @param handler The client handler
     * @param event The LobbyCreateAckEvent
     */
    auto onLobbyCreateAck(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyCreateAckEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_DELETE event
     *
     * @param handler The client handler
     * @param event The LobbyDeleteEvent
     */
    auto onLobbyDelete(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyDeleteEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_DELETE event
     *
     * @param handler The client handler
     * @param event The LobbyDeleteEvent
     */
    auto onLobbyJoin(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_JOIN_ACK event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The LobbyJoinAckEvent
     * @param sceneManager The SceneManager
     */
    auto onLobbyJoinAck(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyJoinAckEvent &event,
                        const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void;

    /**
     * @brief Handle a LOBBY_LEAVE event
     *
     * @param handler The client handler
     * @param event The LobbyLeaveEvent
     */
    auto onLobbyLeave(const std::shared_ptr<Handler> &handler, const rtype::events::LobbyLeaveEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_PLAYER event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The LobbyPlayerEvent
     */
    auto onLobbyPlayer(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::LobbyPlayerEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_READY event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The LobbyReadyEvent
     */
    auto onLobbyReady(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyReadyEvent &event) -> void;

    /**
     * @brief Handle a LOBBY_MESSAGE event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The LobbyReadyEvent
     */
    auto onLobbyMessage(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::LobbyMessageEvent &event) -> void;

    /**
     * @brief Handle a GAME_ASSIGN event
     *
     * @param event The LobbyReadyEvent
     */
    auto onGameAssignId(const rtype::events::GameAssignIdEvent &event) -> void;

    /**
     * @brief Handle a GAME_START event
     *
     * @param handler The client handler
     * @param event The GameStartEvent
     * @param sceneManager The scene manager
     */
    auto onGameStart(const rtype::events::GameStartEvent &event, const std::shared_ptr<rtype::managers::SceneManager> &sceneManager) -> void;

    /**
     * @brief Handle a GAME_UPDATE_METADATA event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The GameUpdateMetadataEvent
     */
    auto onGameUpdateMetadata(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameUpdateMetadataEvent &event) -> void;

    /**
     * @brief Handle a GAME_UPDATE_SCROLL event
     *
     * @param engine The game engine
     * @param event The GameUpdateScrollEvent
     */
    auto onGameUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameUpdateScrollEvent &event) -> void;

    /**
     * @brief Handle a GAME_CLIENT_ACTION event
     *
     * @param handler The client handler
     * @param event The GameClientActionEvent
     */
    auto onGameClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const rtype::events::GameClientActionEvent &event) -> void;

    /**
     * @brief Handle a GAME_FINISHED event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The GameFinishedEvent
     */
    auto onGameFinished(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<rtype::managers::SceneManager> &sceneManager, const rtype::events::GameFinishedEvent &event)
        -> void;

    /**
     * @brief Handle a ENTITY_SPAWN event
     *
     * @param engine The game engine
     * @param handler The client handler
     * @param event The EntitySpawnEvent
     */
    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntitySpawnEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_COLLISION event
     *
     * @param engine The game engine
     * @param event The EntityCollisionEvent
     */
    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityCollisionEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_KILL event
     *
     * @param engine The game engine
     * @param event The EntityKillEvent
     */
    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityKillEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_POSITION event
     *
     * @param engine The game engine
     * @param event The EntityUpdatePositionEvent
     */
    auto onEntityUpdatePosition(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdatePositionEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_VELOCITY event
     *
     * @param engine The game engine
     * @param event The EntityUpdateVelocityEvent
     */
    auto onEntityUpdateVelocity(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateVelocityEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_RECTANGLE event
     *
     * @param engine The game engine
     * @param event The EntityUpdateRectangleEvent
     */
    auto onEntityUpdateRectangle(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateRectangleEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_SCROLL event
     *
     * @param engine The game engine
     * @param event The EntityUpdateScrollEvent
     */
    auto onEntityUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateScrollEvent &event) -> void;

    /**
     * @brief Handle a ENTITY_UPDATE_STATE event
     *
     * @param engine The game engine
     * @param event The EntityUpdateStateEvent
     */
    auto onEntityUpdateState(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateStateEvent &event) -> void;

    /**
     * @brief Handle a GAME_SOUND event
     *
     * @param audio The audio manager
     * @param event The GameSoundEvent
     */
    auto onGameSound(const std::shared_ptr<graphic::library::IAudio> &audio, const rtype::events::GameSoundEvent &event) -> void;

    /**
     * @brief Handle a UI_ACTION event
     *
     * @param engine The game engine
     * @param event The UIActionEvent
     * @param sceneManager The scene manager
     */
    auto onUIAction(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<Handler> &handler, const std::shared_ptr<rtype::managers::SceneManager> &sceneManager,
                    const rtype::events::UIActionEvent &event) -> void;

    /**
     * @brief Handle a DEV_DIRECT_CONNECT event
     *
     * @param handler The client handler
     * @param event The DevDirectConnectEvent
     */
    auto onDevDirectConnect(const std::shared_ptr<Handler> &handler, const rtype::events::DevDirectConnectEvent &event) -> void;
}
