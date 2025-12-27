/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyMessageEvent
*/

#include "events/lobby/LobbyMessageEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyMessageEvent &event) -> std::ostream &
    {
        return os << "LobbyMessageEvent { senderNetworkId: " << event.getSenderNetworkId() << ", message: " << event.getMessage() << " }";
    }

    LobbyMessageEvent::LobbyMessageEvent(enums::EventOrigin origin, uint32_t senderNetworkId, const std::string &message) :
        Event(origin), _senderNetworkId(senderNetworkId), _message(message)
    {
    }

    auto LobbyMessageEvent::getSenderNetworkId(void) const -> uint32_t
    {
        return this->_senderNetworkId;
    }

    auto LobbyMessageEvent::getMessage(void) const -> const std::string &
    {
        return this->_message;
    }
}
