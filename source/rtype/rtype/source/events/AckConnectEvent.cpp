/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AckConnectEvent
*/

#include "events/AckConnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const AckConnectEvent &event) -> std::ostream &
    {
        return os << "AckConnectEvent { sender: " << event.getSender() << ", networkId: " << event.getNetworkId() << " }";
    }

    AckConnectEvent::AckConnectEvent(EventOrigin origin, const game::network::Endpoint &sender, int networkId) :
        Event(origin), _sender(sender), _networkId(networkId)
    {
    }

    auto AckConnectEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto AckConnectEvent::getNetworkId(void) const -> int
    {
        return this->_networkId;
    }
}
