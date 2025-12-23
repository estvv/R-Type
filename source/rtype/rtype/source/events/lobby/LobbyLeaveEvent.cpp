/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyLeaveEvent
*/

#include "events/lobby/LobbyLeaveEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyLeaveEvent &event) -> std::ostream &
    {
        return os << "LobbyLeaveEvent { networkId: " << static_cast<int>(event.getNetworkId()) << " }";
    }

    LobbyLeaveEvent::LobbyLeaveEvent(enums::EventOrigin origin, uint32_t networkId) :
        Event(origin), _networkId(networkId)
    {
    }

    auto LobbyLeaveEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
