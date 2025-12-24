/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ClientSetup
*/

#pragma once

#include <memory>
#include "core/ClientApplication.hpp"
#include "core/GameEngine.hpp"
#include "network/handlers/ClientHandler.hpp"

#include "managers/ClientBinder.hpp"

#include "events/Events.hpp"
#include "logic/ClientLogic.hpp"

#include "components/NetworkDriver.hpp"

#include "systems/NetworkReceiveSystem.hpp"
#include "systems/AISystem.hpp"
#include "systems/CollisionSystem.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"
#include "systems/RenderingSystem.hpp"

#include "network/Unpack.hpp"
#include "network/Pack.hpp"

namespace client::managers
{
    /**
     * @brief Type aliases for network components
     */
    using ClientDriver = game::components::NetworkDriver<game::network::handlers::CLIENT_RECV_BUFFER_SIZE>;

    /**
     * @brief Type alias for the client receive system
     */
    using ClientReceiveSystem = game::systems::NetworkReceiveSystem<rtype::protocol::OpCode, game::network::handlers::CLIENT_RECV_BUFFER_SIZE>;

    /**
     * @brief Setup all client-related components
     *
     * @param engine The game engine
     */
    auto setupComponents(std::shared_ptr<game::core::GameEngine> engine) -> void;

    /**
     * @brief Setup all client-related systems
     *
     * @param engine The game engine
     * @param handler The client network handler
     */
    auto setupSystems(std::shared_ptr<game::core::GameEngine> engine, std::shared_ptr<game::network::handlers::ClientHandler> handler, std::shared_ptr<graphic::raylib::RaylibWrapper> wrapper) -> void;

    /**
     * @brief Subscribe to all client-related events
     *
     * @param engine The game engine
     * @param handler The client network handler
     */
    auto setupSubscribers(std::shared_ptr<game::core::GameEngine> engine, std::shared_ptr<game::network::handlers::ClientHandler> handler, uint32_t &clientId, bool &isRunning) -> void;
}
