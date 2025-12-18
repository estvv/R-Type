/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DisconnectEvent
*/

#include "events/DisconnectEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const DisconnectEvent &event) -> std::ostream &
    {
        return os << "DisconnectEvent { sender: " << event.getSender() << " }";
    }

    DisconnectEvent::DisconnectEvent(enums::EventOrigin origin, const game::network::Endpoint &sender, uint32_t networkId) :
        Event(origin), _sender(sender), _networkId(networkId)
    {
    }

    auto DisconnectEvent::getSender(void) const -> game::network::Endpoint
    {
        return this->_sender;
    }

    auto DisconnectEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }
}
