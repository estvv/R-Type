/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyReadyEvent
*/

#include "events/lobby/LobbyReadyEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyReadyEvent &event) -> std::ostream &
    {
        return os << "LobbyReadyEvent { networkId: " << event.getNetworkId() << ", isReady: " << event.getIsReady() << " }";
    }

    LobbyReadyEvent::LobbyReadyEvent(enums::EventOrigin origin, uint32_t networkId, bool isReady) :
        Event(origin), _networkId(networkId), _isReady(isReady)
    {
    }

    auto LobbyReadyEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto LobbyReadyEvent::getIsReady(void) const -> bool
    {
        return this->_isReady;
    }
}
