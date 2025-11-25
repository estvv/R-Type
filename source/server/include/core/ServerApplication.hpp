/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerApplication
*/

#pragma once

#include <iostream>
#include <string>
#include "network/Server.hpp"
#include "ecs/Registry.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"
#include "components/NetworkServer.hpp"
#include "components/NetworkClient.hpp"
#include "systems/MovementSystem.hpp"
#include "systems/NetworkReceiveSystem.hpp"

namespace core
{
    class ServerApplication
    {
        public:
            ServerApplication(const std::string &port);

            ~ServerApplication() = default;

            auto run(void) -> void;

        private:
            auto _initComponents(void) -> void;
            auto _initSystems(void) -> void;
            auto _initEntities(void) -> void;

            ecs::Registry _registry;

            std::shared_ptr<network::Server> _server;

            bool _isRunning;
    };
}
