/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerApplication
*/

#pragma once

#include <iostream>
#include <string>
#include "components/NetworkClient.hpp"
#include "components/NetworkDriver.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"

#include "ecs/Registry.hpp"
#include "network/handlers/ClientHandler.hpp"
#include "network/handlers/ServerHandler.hpp"
#include "protocol/ServerProtocol.hpp"
#include "systems/NetworkReceiveSystem.hpp"

#include "managers/EventManager.hpp"

#include "core/Engine.hpp"
#include "events/PingEvent.hpp"
#include "events/PongEvent.hpp"
#include "protocol/GameProtocol.hpp"

namespace server::core
{
    /**
     * @brief ServerApplication class
     */
    class ServerApplication
    {
        public:
            /**
             * @brief Type aliases for better readability
             */
            using ServerDriver = engine::components::NetworkDriver<engine::network::handlers::SERVER_RECV_BUFFER_SIZE>;

            /**
             * @brief Type alias for the server receive system
             */
            using ServerReceiveSystem = engine::systems::NetworkReceiveSystem<game::protocol::OpCode, engine::network::handlers::SERVER_RECV_BUFFER_SIZE>;

            /**
             * @brief Construct a new Server Application object
             *
             * @param port The port to listen on
             */
            ServerApplication(const std::string &port);

            /**
             * @brief Destroy the Server Application object
             */
            ~ServerApplication() = default;

            /**
             * @brief Run the server application
             */
            auto run(void) -> void;

        private:
            /**
             * @brief Register all components
             */
            auto _setupComponents(void) -> void;

            /**
             * @brief Register all systems
             */
            auto _setupSystems(void) -> void;

            /**
             * @brief Spawn initial entities
             */
            auto _setupNetwork(void) -> void;

            /**
             * @brief Is the server running
             */
            bool _isRunning;

            /**
             * @brief The ECS registry
             */
            std::unique_ptr<engine::core::Engine> _engine;

            /**
             * @brief The server handler
             */
            std::shared_ptr<engine::network::handlers::ServerHandler> _server;
    };
}
