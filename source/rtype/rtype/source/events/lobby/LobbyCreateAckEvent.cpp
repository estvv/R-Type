/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyCreateAckEvent
*/

#include "events/lobby/LobbyCreateAckEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyCreateAckEvent &event) -> std::ostream &
    {
        return os << "LobbyCreateAckEvent { networkId: " << event.getNetworkId() << ", status: " << static_cast<int>(event.getStatus()) << ", lobbyId: " << event.getLobbyId() << " }";
    }

    LobbyCreateAckEvent::LobbyCreateAckEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t status, uint32_t lobbyId) :
        Event(origin), _networkId(networkId), _status(status), _lobbyId(lobbyId)
    {
    }

    auto LobbyCreateAckEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto LobbyCreateAckEvent::getStatus(void) const -> uint8_t
    {
        return this->_status;
    }

    auto LobbyCreateAckEvent::getLobbyId(void) const -> uint32_t
    {
        return this->_lobbyId;
    }
}
