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
        return os << "LobbyJoinAckEvent { networkId: " << event.getNetworkId() << ", status: " << static_cast<int>(event.getStatus()) << " }";
    }

    LobbyJoinAckEvent::LobbyJoinAckEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t status) :
        Event(origin), _networkId(networkId), _status(status)
    {
    }

    auto LobbyJoinAckEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto LobbyJoinAckEvent::getStatus(void) const -> uint8_t
    {
        return this->_status;
    }
}
