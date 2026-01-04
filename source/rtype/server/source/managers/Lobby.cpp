/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Lobby
*/

#include "managers/Lobby.hpp"

namespace server::managers
{
    Lobby::Lobby(uint32_t id, uint32_t ownerId, const uint8_t &maxPlayers, const std::string &name, const std::string &password) :
        _id(id), _ownerId(ownerId), _maxPlayers(maxPlayers), _name(name), _password(password)
    {
    }

    auto Lobby::addPlayer(const game::network::Endpoint &endpoint) -> void
    {
        this->_players.insert(endpoint);
    }

    auto Lobby::removePlayer(const game::network::Endpoint &endpoint) -> void
    {
        this->_players.erase(endpoint);
    }

    auto Lobby::hasPlayer(const game::network::Endpoint &endpoint) const -> bool
    {
        return this->_players.find(endpoint) != _players.end();
    }

    auto Lobby::getPlayers() const -> const std::set<game::network::Endpoint> &
    {
        return this->_players;
    }

    auto Lobby::getId() const -> uint32_t
    {
        return this->_id;
    }

    auto Lobby::getOwnerId() const -> uint32_t
    {
        return this->_ownerId;
    }

    auto Lobby::setOwnerId(uint32_t ownerId) -> void
    {
        this->_ownerId = ownerId;
    }

    auto Lobby::setMaxPlayers(uint8_t maxPlayers) -> void
    {
        this->_maxPlayers = maxPlayers;
    }

    auto Lobby::getMaxPlayers() const -> uint8_t
    {
        return this->_maxPlayers;
    }

    auto Lobby::getName() const -> const std::string &
    {
        return this->_name;
    }

    auto Lobby::setPassword(const std::string &password) -> void
    {
        this->_password = password;
    }

    auto Lobby::getPassword() const -> const std::string &
    {
        return this->_password;
    }

    auto Lobby::isPublic() const -> bool
    {
        return this->_password.empty();
    }
}
