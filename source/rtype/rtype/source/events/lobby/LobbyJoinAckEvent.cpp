/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyJoinAckEvent
*/

#include "events/lobby/LobbyJoinAckEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyJoinAckEvent &event) -> std::ostream &
    {
        return os << "LobbyJoinAckEvent { status: " << static_cast<int>(event.getStatus()) << " }";
    }

    LobbyJoinAckEvent::LobbyJoinAckEvent(enums::EventOrigin origin, uint8_t status) :
        Event(origin), _status(status)
    {
    }

    auto LobbyJoinAckEvent::getStatus(void) const -> uint8_t
    {
        return this->_status;
    }
}
