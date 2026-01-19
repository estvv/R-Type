/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyNetworkHandler
*/

#pragma once

#include "network/handlers/ServerHandler.hpp"

namespace server::managers
{
    class LobbyNetworkHandler : public game::network::handlers::ServerHandler
    {
        public:
            LobbyNetworkHandler(const std::shared_ptr<game::network::handlers::ServerHandler> &mainServer);
            ~LobbyNetworkHandler() override = default;

            auto sendTo(const game::network::Packet &packet, const game::network::Endpoint &endpoint) -> void override;
            auto sendTo(const game::network::Packet &packet, uint32_t id) -> void override;
            auto sendTo(const game::network::NetworkData &data) -> void override;
            auto broadcast(const game::network::Packet &packet) -> void override;

            auto addClient(uint32_t id, const game::network::Endpoint &endpoint, const std::string &username) -> void override;
            auto removeClient(const game::network::Endpoint &endpoint) -> void override;
            auto removeClient(uint32_t id) -> void override;

            auto getClientEndpoint(uint32_t id) -> game::network::Endpoint override;
            auto getClientNetworkID(const game::network::Endpoint &endpoint) -> uint32_t override;
            auto getClientUsername(uint32_t id) -> std::string override;

            auto getRTT(uint32_t id) -> double override;

            auto pushPacket(const game::network::NetworkData &data) -> void;

        private:
            std::shared_ptr<game::network::handlers::ServerHandler> _mainServer;

            struct LobbyClient
            {
                    game::network::Endpoint endpoint;
                    std::string username;
            };

            std::mutex _clientsMutex;
            std::unordered_map<uint32_t, LobbyClient> _lobbyClients;
    };
}
