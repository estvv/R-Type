/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkDisconnectEvent
*/

#include "events/network/NetworkDisconnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const NetworkDisconnectEvent &event) -> std::ostream &
    {
        return os << "NetworkDisconnectEvent { endpoint: " << event.getIssuer() << " }";
    }

    NetworkDisconnectEvent::NetworkDisconnectEvent(enums::EventOrigin origin, const game::network::Endpoint &endpoint) :
        Event(origin, endpoint)
    {
    }
}
