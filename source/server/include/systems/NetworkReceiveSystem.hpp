/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkReceiveSystem
*/

#pragma once

#include <map>

#include "enums/OpCode.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"
#include "components/NetworkServer.hpp"
#include "components/NetworkClient.hpp"

namespace systems
{
    using PacketHandler = std::function<void(ecs::Registry &, std::shared_ptr<network::Server>, network::Packet &, network::Endpoint &)>;

    class NetworkReceiveSystem
    {
        public:
            NetworkReceiveSystem(std::shared_ptr<network::Server> server);

            ~NetworkReceiveSystem() = default;

            auto operator()(ecs::Registry &registry, ecs::SparseArray<components::NetworkServer> &drivers) -> void;

        private:
            auto handleConnect(ecs::Registry &r, std::shared_ptr<network::Server> server, network::Packet &p, network::Endpoint &ep) -> void;
            auto handleDisconnect(ecs::Registry &r, std::shared_ptr<network::Server> server, network::Packet &p, network::Endpoint &ep) -> void;
            auto handlePing(ecs::Registry &r, std::shared_ptr<network::Server> server, network::Packet &p, network::Endpoint &ep) -> void;

            std::shared_ptr<network::Server> _server;

            std::map<enums::OpCode, PacketHandler> _handlers;
    };
}
