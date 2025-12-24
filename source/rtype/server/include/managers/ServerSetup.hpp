/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ServerSetup
*/

#pragma once

#include <memory>
#include "core/GameEngine.hpp"
#include "network/handlers/ServerHandler.hpp"

#include "managers/ServerBinder.hpp"

#include "events/Events.hpp"
#include "logic/ServerLogic.hpp"

#include "components/NetworkDriver.hpp"

#include "systems/NetworkReceiveSystem.hpp"
#include "systems/AISystem.hpp"
#include "systems/CollisionSystem.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"

#include "network/Unpack.hpp"
#include "network/Pack.hpp"

namespace server::managers
{
    /**
     * @brief Type alias for the server receive system
     */
    using ServerReceiveSystem = game::systems::NetworkReceiveSystem<rtype::protocol::OpCode, game::network::handlers::SERVER_RECV_BUFFER_SIZE>;

    /**
     * @brief Type aliases for better readability
     */
    using ServerDriver = game::components::NetworkDriver<game::network::handlers::SERVER_RECV_BUFFER_SIZE>;

    /**
     * @brief Setup all server-related components
     *
     * @param engine The game engine
     */
    auto setupComponents(std::shared_ptr<game::core::GameEngine> engine) -> void;

    /**
     * @brief Setup all server-related systems
     *
     * @param engine The game engine
     * @param handler The server network handler
     */
    auto setupSystems(std::shared_ptr<game::core::GameEngine> engine, std::shared_ptr<game::network::handlers::ServerHandler> handler) -> void;

    /**
     * @brief Subscribe to all server-related events
     *
     * @param engine The game engine
     * @param handler The server network handler
     */
    auto setupSubscribers(std::shared_ptr<game::core::GameEngine> engine, std::shared_ptr<game::network::handlers::ServerHandler> handler) -> void;
}
