/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyDeleteEvent
*/

#include "events/lobby/LobbyDeleteEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyDeleteEvent &event) -> std::ostream &
    {
        return os << "LobbyDeleteEvent { networkId: " << event.getIssuer() << " }";
    }

    LobbyDeleteEvent::LobbyDeleteEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint) :
        Event(origin, endpoint)
    {
    }
}
