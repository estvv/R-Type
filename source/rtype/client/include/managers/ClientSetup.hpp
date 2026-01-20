/*
** EPITECH PROJECT, 2025
** R-Type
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

// #include "systems/AISystem.hpp"
#include "systems/AnimationSystem.hpp"
#include "systems/HitboxSystem.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"
#include "systems/game/ClientPredictionSystem.hpp"

#include "network/Pack.hpp"
#include "network/Unpack.hpp"

namespace client::managers
{
    /**
     * @brief Network Driver specialized for the client
     */
    using ClientDriver = game::components::NetworkDriver<game::network::PACKET_MAX_SIZE>;

    /**
     * @brief Network Receive System specialized for the client
     */
    using ClientReceiveSystem = game::systems::NetworkReceiveSystem<rtype::protocol::OpCode, game::network::PACKET_MAX_SIZE>;

    /**
     * @brief Setup all client-related components and systems
     *
     * @param engine The game engine
     * @param graphics The graphics interface
     * @param input The input interface
     * @param clientConfig The client configuration
     */
    auto setup(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<graphic::library::IRender> &graphics, const std::shared_ptr<graphic::library::IInput> &input,
               const engine::config::JsonObject &clientConfig) -> void;

    /**
     * @brief Setup all client-related systems
     *
     * @param engine The game engine
     * @param handler The client network handler
     */
    auto setupNetworkSystems(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ClientHandler> &handler) -> void;

    /**
     * @brief Subscribe to all client-related events
     *
     * @param engine The game engine
     * @param handler The client network handler
     */
    auto setupSubscribers(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<game::network::handlers::ClientHandler> &handler,
                          const std::shared_ptr<rtype::managers::SceneManager> &sceneManager, const std::shared_ptr<graphic::library::IAudio> &audio) -> void;

    /**
     * @brief Setup the keybinds for inputs events
     *
     * @param engine The game engine
     * @param wrapper The graphic wrapper
     * @param config Configuration JSON object
     */
    auto setupKeybinds(const std::shared_ptr<game::core::GameEngine> &engine, const std::shared_ptr<graphic::raylib::RaylibWrapper> &wrapper, const engine::config::JsonObject &config) -> void;
}
