/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyKickEvent
*/

#include "events/lobby/LobbyKickEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyKickEvent &event) -> std::ostream &
    {
        return os << "LobbyKickEvent { ownerNetworkId: " << event.getOwnerNetworkId() << ", kickedNetworkId: " << event.getKickedNetworkId() << " }";
    }

    LobbyKickEvent::LobbyKickEvent(enums::EventOrigin origin, uint32_t ownerNetworkId, uint32_t kickedNetworkId) :
        Event(origin), _ownerNetworkId(ownerNetworkId), _kickedNetworkId(kickedNetworkId)
    {
    }

    auto LobbyKickEvent::getOwnerNetworkId(void) const -> uint32_t
    {
        return this->_ownerNetworkId;
    }

    auto LobbyKickEvent::getKickedNetworkId(void) const -> uint32_t
    {
        return this->_kickedNetworkId;
    }
}
