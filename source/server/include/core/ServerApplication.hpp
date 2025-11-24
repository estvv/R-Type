/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ServerApplication
*/

#pragma once

#include <iostream>
#include <string>
#include "network/Server.hpp"

namespace core
{
    class ServerApplication
    {
        public:
            ServerApplication(const std::string &port);

            ~ServerApplication() = default;

            auto run(void) -> void;

        private:
            std::shared_ptr<network::Server> _server;

            bool _isRunning;
    };
}
