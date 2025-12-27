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
        return os << "NetworkDisconnectEvent { sender: " << event.getSender() << " }";
    }

    NetworkDisconnectEvent::NetworkDisconnectEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, uint32_t networkId) :
        Event(origin), _sender(sender), _networkId(networkId)
    {
    }

    auto NetworkDisconnectEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto NetworkDisconnectEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
