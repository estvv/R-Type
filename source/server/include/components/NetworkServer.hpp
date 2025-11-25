/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** NetworkServer
*/

#pragma once

#include <memory>
#include "network/Server.hpp"

namespace components
{
    class NetworkServer
    {
        public:
            NetworkServer(std::shared_ptr<network::Server> server);

            ~NetworkServer() = default;

            auto getServerInstance(void) -> std::shared_ptr<network::Server>;

            auto setServerInstance(std::shared_ptr<network::Server> server) -> void = delete;

        private:
            std::shared_ptr<network::Server> _server;
    };
}
