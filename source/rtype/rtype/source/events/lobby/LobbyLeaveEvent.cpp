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
        return os << "LobbyLeaveEvent { networkId: " << event.getIssuer() << " }";
    }

    LobbyLeaveEvent::LobbyLeaveEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint) :
        Event(origin, endpoint)
    {
    }
}
