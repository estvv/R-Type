/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** SendMessageEvent
*/

#include "events/SendMessageEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const SendMessageEvent &event) -> std::ostream &
    {
        return os << "SendMessageEvent { senderNetworkId: " << event.getSenderNetworkId() << ", message: " << event.getMessage() << " }";
    }

    SendMessageEvent::SendMessageEvent(enums::EventOrigin origin, uint32_t senderNetworkId, const std::string &message) :
        Event(origin), _senderNetworkId(senderNetworkId), _message(message)
    {
    }

    auto SendMessageEvent::getSenderNetworkId(void) const -> uint32_t
    {
        return this->_senderNetworkId;
    }

    auto SendMessageEvent::getMessage(void) const -> const std::string &
    {
        return this->_message;
    }
}
