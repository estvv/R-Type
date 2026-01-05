/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyFetchEvent
*/

#include "events/lobby/LobbyFetchEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyFetchEvent &event) -> std::ostream &
    {
        return os << "LobbyFetchEvent { endpoint: " << event.getIssuer() << " }";
    }

    LobbyFetchEvent::LobbyFetchEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint) :
        Event(origin, endpoint)
    {
    }

}
