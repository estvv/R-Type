/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** NetworkServer
*/

#include "components/NetworkServer.hpp"

namespace components
{
    NetworkServer::NetworkServer(std::shared_ptr<network::Server> server) :
        _server(server)
    {
    }

    auto NetworkServer::getServerInstance(void) -> std::shared_ptr<network::Server>
    {
        return _server;
    }
}
