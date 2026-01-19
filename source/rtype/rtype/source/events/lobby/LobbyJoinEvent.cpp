/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyJoinEvent
*/

#include "events/lobby/LobbyJoinEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyJoinEvent &event) -> std::ostream &
    {
        return os << "LobbyJoinEvent { endpoint: " << event.getIssuer() << ", lobbyId: " << static_cast<int>(event.getLobbyId()) << " }";
    }

    LobbyJoinEvent::LobbyJoinEvent(enums::EventOrigin origin, uint32_t lobbyId, const game::network::Endpoint &endpoint) :
        Event(origin, endpoint), _lobbyId(lobbyId)
    {
    }

    auto LobbyJoinEvent::getLobbyId(void) const -> uint32_t
    {
        return this->_lobbyId;
    }
}
