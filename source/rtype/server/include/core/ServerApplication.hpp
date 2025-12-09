/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerApplication
*/

#pragma once

#include <cstdint>
#include <iostream>
#include <string>

#include "components/NetworkDriver.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"

#include "ecs/Registry.hpp"
#include "network/handlers/ClientHandler.hpp"
#include "network/handlers/ServerHandler.hpp"
#include "protocol/ServerProtocol.hpp"
#include "systems/CollisionSystem.hpp"
#include "systems/DamageSystem.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"

#include "managers/EventManager.hpp"

#include "events/ConnectEvent.hpp"
#include "events/DisconnectEvent.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "events/SpawnEvent.hpp"

#include "events/Pack.hpp"
#include "events/Unpack.hpp"

#include "logic/ServerLogic.hpp"

#include "systems/MovementSystem.hpp"

#include "protocol/GameProtocol.hpp"
#include "protocol/ServerProtocol.hpp"

#include "logic/RTypeLogic.hpp"

#include "core/GameEngine.hpp"

#include "managers/ServerBinder.hpp"

#include "application/IApplication.hpp"

namespace server::core
{
    /**
     * @brief ServerApplication class
     */
    class ServerApplication : virtual public game::application::IApplication
    {
        public:
            /**
             * @brief Type aliases for better readability
             */
            using ServerDriver = game::components::NetworkDriver<game::network::handlers::SERVER_RECV_BUFFER_SIZE>;

            /**
             * @brief Type alias for the server receive system
             */
            using ServerReceiveSystem = game::systems::NetworkReceiveSystem<rtype::protocol::OpCode, game::network::handlers::SERVER_RECV_BUFFER_SIZE>;

            /**
             * @brief Construct a new Server Application object
             *
             * @param port The port to listen on
             */
            ServerApplication(const std::string &port);

            /**
             * @brief Run the server application
             */
            auto run(void) -> void override;

            /**
             * @brief Initialize the server application
             */
            auto init(const std::string &configPath) -> void override;

        private:
            /**
             * @brief Bind all client components to the factory
             */
            auto _bindComponents(void) -> void override;

            /**
             * @brief Initialize configuration from JSON object
             *
             * @param serverConfig Configuration JSON object
             */
            auto _initConfig(const engine::config::JsonObject &serverConfig) -> void override;

            /**
             * @brief Register the systems of ECS
             */
            auto _setupSystems(void) -> void override;

            /**
             * @brief Setup the subscriber for network events
             */
            auto _setupSubscribers(void) -> void override;

            /**
             * @brief Spawn entities from configuration
             *
             * @param serverConfig Configuration JSON object
             */
            auto _spawnEntities(const engine::config::JsonObject &serverConfig) -> void override;

            /**
             * @brief Is the server running
             */
            bool _isRunning;

            /**
             * @brief The tick rate of the server
             */
            uint8_t _tickRate;

            /**
             * @brief The ECS registry
             */
            std::unique_ptr<game::core::GameEngine> _gameEngine;

            /**
             * @brief The server handler
             */
            std::shared_ptr<game::network::handlers::ServerHandler> _server;

            /**
             * @brief The damage system
             */
            std::shared_ptr<rtype::systems::DamageSystem> _damageSystem;
    };
}
