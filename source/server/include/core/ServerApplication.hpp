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

#include "events/types/PingEventType.hpp"
#include "events/types/PongEventType.hpp"

namespace core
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
            using ServerDriver = components::NetworkDriver<network::handlers::SERVER_RECV_BUFFER_SIZE>;

            /**
             * @brief Type alias for the server receive system
             */
            using ServerReceiveSystem = systems::NetworkReceiveSystem<network::handlers::SERVER_RECV_BUFFER_SIZE>;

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
            auto _registerComponents(void) -> void;

            /**
             * @brief Register all systems
             */
            auto _registerSystems(void) -> void;

            /**
             * @brief Spawn initial entities
             */
            auto _spawnEntities(void) -> void;

            /**
             * @brief The ECS registry
             */
            ecs::Registry _registry;

            /**
             * @brief The server handler
             */
            std::shared_ptr<network::handlers::ServerHandler> _server;

            std::shared_ptr<managers::EventManager> _eventManager;

            /**
             * @brief Is the server running
             */
            bool _isRunning;
    };
}
