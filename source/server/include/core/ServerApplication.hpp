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
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"

namespace core
{
    class ServerApplication
    {
            using ServerDriver        = components::NetworkDriver<network::handlers::SERVER_RECV_BUFFER_SIZE>;
            using ServerReceiveSystem = systems::NetworkReceiveSystem<network::handlers::SERVER_RECV_BUFFER_SIZE>;

        public:
            ServerApplication(const std::string &port);

            ~ServerApplication() = default;

            auto run(void) -> void;

        private:
            auto _registerComponents(void) -> void;
            auto _registerSystems(void) -> void;
            auto _spawnEntities(void) -> void;

            ecs::Registry _registry;

            std::shared_ptr<network::handlers::ServerHandler> _server;

            bool _isRunning;
    };
}
