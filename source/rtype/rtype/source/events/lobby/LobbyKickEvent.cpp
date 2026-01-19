/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyKickEvent
*/

#include "events/lobby/LobbyKickEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const LobbyKickEvent &event) -> std::ostream &
    {
        return os << "LobbyKickEvent { ownerNetworkId: " << event.getIssuer() << ", kickedNetworkId: " << event.getKickedNetworkId() << " }";
    }

    LobbyKickEvent::LobbyKickEvent(enums::EventOrigin origin, uint32_t kickedNetworkId, const game::network::Endpoint &endpoint) :
        Event(origin, endpoint), _kickedNetworkId(kickedNetworkId)
    {
    }

    auto LobbyKickEvent::getKickedNetworkId(void) const -> uint32_t
    {
        return this->_kickedNetworkId;
    }
}
