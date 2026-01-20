/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerSetup
*/

#pragma once

#include <memory>
#include "core/GameEngine.hpp"
#include "network/handlers/ServerHandler.hpp"

#include "managers/LobbyManager.hpp"
#include "managers/ServerBinder.hpp"

#include "events/Events.hpp"
#include "logic/ServerLogic.hpp"

#include "components/NetworkDriver.hpp"

#include "systems/AISystem.hpp"
#include "systems/HitboxSystem.hpp"
#include "systems/MetadataSystem.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"
#include "systems/ServerReconciliationSystem.hpp"
#include "systems/StatsSystem.hpp"
#include "systems/WaveSystem.hpp"
#include "systems/WeaponSystem.hpp"

#include "network/Pack.hpp"
#include "network/Unpack.hpp"

namespace server::managers
{
    /**
     * @brief Network Receive System specialized for the server
     */
    using ServerReceiveSystem = game::systems::NetworkReceiveSystem<rtype::protocol::OpCode, game::network::PACKET_MAX_SIZE>;

    /**
     * @brief Network Driver specialized for the server
     */
    using ServerDriver = game::components::NetworkDriver<game::network::PACKET_MAX_SIZE>;

    /**
     * @brief Setup the server systems
     *
     * @param engine The game engine
     * @param handler The server handler
     */
    auto setup(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ServerHandler> &handler = nullptr) -> void;

    /**
     * @brief Setup all server-related systems
     *
     * @param engine The game engine
     * @param handler The server network handler
     * @param lobbyManager The lobby manager
     */
    auto setupNetworkSystems(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ServerHandler> &handler,
                             const std::shared_ptr<server::managers::LobbyManager> &lobbyManager = nullptr) -> void;

    /**
     * @brief Subscribe to all server-related events
     *
     * @param engine The game engine
     * @param handler The server network handler
     * @param sceneManager The scene manager
     * @param lobbyManager The lobby manager
     * @param database The server database
     */
    auto setupSubscribers(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ServerHandler> &handler,
                          const std::shared_ptr<rtype::managers::SceneManager> &sceneManager, const std::shared_ptr<server::managers::LobbyManager> &lobbyManager,
                          const std::shared_ptr<server::managers::ServerDatabase> &database) -> void;
}
