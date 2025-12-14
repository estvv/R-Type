/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** DeathEvent
*/

#include "events/DeathEvent.hpp"

namespace rtype::events
{

    auto operator<<(std::ostream &os, const DeathEvent &event) -> std::ostream &
    {
        return os << "DeathEvent(NetworkId: " << event.getNetworkId() << ", Origin: " << static_cast<int>(event.getOrigin()) << ")";
    }

    DeathEvent::DeathEvent(EventOrigin origin, int networkId) :
        Event(origin), _networkId(networkId)
    {
    }

    auto DeathEvent::getNetworkId() const -> int
    {
        return _networkId;
    }
}
