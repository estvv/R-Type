/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyManager
*/

#include "managers/LobbyManager.hpp"

namespace server::managers
{
    LobbyManager::LobbyManager(const std::shared_ptr<ServerDatabase> &database) :
        _database(database)
    {
    }

    auto LobbyManager::createLobby(uint32_t ownerId, const uint8_t &maxPlayers, const std::string &name) -> uint32_t
    {
        uint32_t id = (this->_nextLobbyId)++;
        this->_lobbies.emplace(id, std::make_shared<Lobby>(id, ownerId, maxPlayers, name, this->_database));
        return id;
    }

    auto LobbyManager::deleteLobby(uint32_t id) -> bool
    {
        return this->_lobbies.erase(id) > 0;
    }

    auto LobbyManager::getLobby(uint32_t id) -> std::shared_ptr<Lobby>
    {
        if (this->_lobbies.find(id) != this->_lobbies.end()) {
            return this->_lobbies[id];
        }
        return nullptr;
    }

    auto LobbyManager::getLobbies(void) -> const std::map<uint32_t, std::shared_ptr<Lobby>> &
    {
        return this->_lobbies;
    }

    auto LobbyManager::getLobbyByPlayer(const game::network::Endpoint &endpoint) -> std::shared_ptr<Lobby>
    {
        for (auto &[id, lobby] : this->_lobbies) {
            const auto &players = lobby->getPlayers();
            for (const auto &[playerId, playerInfo] : players) {
                if (playerInfo.endpoint == endpoint) {
                    return lobby;
                }
            }
        }
        return nullptr;
    }

    auto LobbyManager::cleanupFinishedLobbies(void) -> void
    {
        std::erase_if(this->_lobbies, [](const auto &pair) -> bool {
            return pair.second->isFinished();
        });
    }
}
