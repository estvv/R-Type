/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyStatusEvent
*/

#include "events/lobby/LobbyStatusEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyStatusEvent &event) -> std::ostream &
    {
        return os << "LobbyStatusEvent { ownerNetworkId: " << event.getOwnerNetworkId() << ", lobbyId: " << static_cast<int>(event.getLobbyId())
                  << ", currentPlayers: " << static_cast<int>(event.getCurrentPlayers()) << " }";
    }

    LobbyStatusEvent::LobbyStatusEvent(enums::EventOrigin origin, uint32_t ownerNetworkId, uint8_t lobbyId, uint8_t currentPlayers, std::vector<PlayerInfo> players,
                                       std::vector<MessageInfo> messages) :
        Event(origin), _ownerNetworkId(ownerNetworkId), _lobbyId(lobbyId), _currentPlayers(currentPlayers), _players(std::move(players)), _messages(std::move(messages))
    {
    }

    auto LobbyStatusEvent::getOwnerNetworkId(void) const -> uint32_t
    {
        return this->_ownerNetworkId;
    }

    auto LobbyStatusEvent::getLobbyId(void) const -> uint8_t
    {
        return this->_lobbyId;
    }

    auto LobbyStatusEvent::getCurrentPlayers(void) const -> uint8_t
    {
        return this->_currentPlayers;
    }

    auto LobbyStatusEvent::getPlayers(void) const -> const std::vector<PlayerInfo> &
    {
        return this->_players;
    }

    auto LobbyStatusEvent::getMessages(void) const -> const std::vector<MessageInfo> &
    {
        return this->_messages;
    }
}
