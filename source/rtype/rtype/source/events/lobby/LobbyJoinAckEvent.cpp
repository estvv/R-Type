/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyJoinAckEvent
*/

#include "events/lobby/LobbyJoinAckEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyJoinAckEvent &event) -> std::ostream &
    {
        return os << "LobbyJoinAckEvent { status: " << static_cast<int>(event.getStatus()) << ", ownerNetworkId: " << event.getOwnerNetworkId() << ", lobbyId: " << static_cast<int>(event.getLobbyId())
                  << ", currentPlayers: " << static_cast<int>(event.getCurrentPlayers()) << " }";
    }

    LobbyJoinAckEvent::LobbyJoinAckEvent(enums::EventOrigin origin, uint8_t status, uint32_t ownerNetworkId, uint8_t lobbyId, uint8_t currentPlayers, std::vector<PlayerInfo> players) :
        Event(origin), _status(status), _ownerNetworkId(ownerNetworkId), _lobbyId(lobbyId), _currentPlayers(currentPlayers), _players(std::move(players))
    {
    }

    auto LobbyJoinAckEvent::getStatus(void) const -> uint8_t
    {
        return this->_status;
    }

    auto LobbyJoinAckEvent::getOwnerNetworkId(void) const -> uint32_t
    {
        return this->_ownerNetworkId;
    }

    auto LobbyJoinAckEvent::getLobbyId(void) const -> uint8_t
    {
        return this->_lobbyId;
    }

    auto LobbyJoinAckEvent::getCurrentPlayers(void) const -> uint8_t
    {
        return this->_currentPlayers;
    }

    auto LobbyJoinAckEvent::getPlayers(void) const -> const std::vector<PlayerInfo> &
    {
        return this->_players;
    }
}
