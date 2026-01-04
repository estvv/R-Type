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
        return os << "LobbyCreateAckEvent { status: " << static_cast<int>(event.getStatus()) << ", lobbyId: " << static_cast<int>(event.getLobbyId()) << " }";
    }

    LobbyCreateAckEvent::LobbyCreateAckEvent(enums::EventOrigin origin, uint8_t status, uint32_t lobbyId) :
        Event(origin), _status(status), _lobbyId(lobbyId)
    {
    }

    auto LobbyCreateAckEvent::getStatus(void) const -> uint8_t
    {
        return this->_status;
    }

    auto LobbyCreateAckEvent::getLobbyId(void) const -> uint8_t
    {
        return this->_lobbyId;
    }
}
