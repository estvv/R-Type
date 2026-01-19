/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyCreateAckEvent
*/

#include "events/lobby/LobbyCreateAckEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyCreateAckEvent &event) -> std::ostream &
    {
        return os << "LobbyCreateAckEvent { endpoint: " << event.getIssuer() << ", status: " << static_cast<int>(event.getStatus()) << ", lobbyId: " << event.getLobbyId() << " }";
    }

    LobbyCreateAckEvent::LobbyCreateAckEvent(enums::EventOrigin origin, uint8_t status, uint32_t lobbyId, const game::network::Endpoint &endpoint) :
        Event(origin, endpoint), _status(status), _lobbyId(lobbyId)
    {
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
