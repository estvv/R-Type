/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyNetworkHandler
*/

#include "managers/LobbyNetworkHandler.hpp"

namespace server::managers
{
    LobbyNetworkHandler::LobbyNetworkHandler(std::shared_ptr<game::network::handlers::ServerHandler> mainServer) :
        game::network::handlers::ServerHandler(this->_ioContext), _mainServer(std::move(mainServer))
    {
    }

    auto LobbyNetworkHandler::sendTo(const game::network::Packet &packet, const game::network::Endpoint &endpoint) -> void
    {
        this->_mainServer->sendTo(packet, endpoint);
    }

    auto LobbyNetworkHandler::sendTo(const game::network::Packet &packet, uint32_t id) -> void
    {
        this->_mainServer->sendTo(packet, id);
    }

    auto LobbyNetworkHandler::sendTo(const game::network::NetworkData &data) -> void
    {
        this->_mainServer->sendTo(data);
    }

    auto LobbyNetworkHandler::broadcast(const game::network::Packet &packet) -> void
    {
        std::lock_guard<std::mutex> lock(this->_clientsMutex);
        for (const auto &client : this->_lobbyClients) {
            this->_mainServer->sendTo(packet, client.second.endpoint);
        }
    }

    auto LobbyNetworkHandler::addClient(uint32_t id, const game::network::Endpoint &endpoint, const std::string &username) -> void
    {
        std::lock_guard<std::mutex> lock(this->_clientsMutex);
        this->_lobbyClients[id] = {.endpoint = endpoint, .username = username};
    }

    auto LobbyNetworkHandler::removeClient(const game::network::Endpoint &endpoint) -> void
    {
        std::lock_guard<std::mutex> lock(this->_clientsMutex);
        for (auto it = this->_lobbyClients.begin(); it != this->_lobbyClients.end();) {
            if (it->second.endpoint == endpoint) {
                it = this->_lobbyClients.erase(it);
            } else {
                it++;
            }
        }
    }

    auto LobbyNetworkHandler::removeClient(uint32_t id) -> void
    {
        std::lock_guard<std::mutex> lock(this->_clientsMutex);
        this->_lobbyClients.erase(id);
    }

    auto LobbyNetworkHandler::getClientEndpoint(uint32_t id) -> game::network::Endpoint
    {
        std::lock_guard<std::mutex> lock(this->_clientsMutex);
        if (this->_lobbyClients.find(id) != this->_lobbyClients.end()) {
            return this->_lobbyClients.at(id).endpoint;
        }
        return this->_mainServer->getClientEndpoint(id);
    }

    auto LobbyNetworkHandler::getClientNetworkID(const game::network::Endpoint &endpoint) -> uint32_t
    {
        std::lock_guard<std::mutex> lock(this->_clientsMutex);
        for (const auto &client : this->_lobbyClients) {
            if (client.second.endpoint == endpoint) {
                return client.first;
            }
        }
        return this->_mainServer->getClientNetworkID(endpoint);
    }

    auto LobbyNetworkHandler::getClientUsername(uint32_t id) -> std::string
    {
        std::lock_guard<std::mutex> lock(this->_clientsMutex);
        if (this->_lobbyClients.find(id) != this->_lobbyClients.end()) {
            return this->_lobbyClients.at(id).username;
        }
        return this->_mainServer->getClientUsername(id);
    }

    auto LobbyNetworkHandler::pushPacket(const game::network::NetworkData &data) -> void
    {
        std::scoped_lock<std::mutex> lock(this->_queueMutex.getInstance());
        this->_incomingPackets.push_back(data);
    }
}
