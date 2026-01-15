/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameAssignIdEvent
*/

#include "events/game/GameAssignIdEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameAssignIdEvent &event) -> std::ostream &
    {
        return os << "GameAssignIdEvent { clientNetworkId: " << event.getClientNetworkId() << ", playerNetworkId: " << event.getPlayerNetworkId() << " }";
        ;
    }

    GameAssignIdEvent::GameAssignIdEvent(enums::EventOrigin origin, uint32_t clientNetworkId, uint32_t playerNetworkId) :
        Event(origin), _clientNetworkId(clientNetworkId), _playerNetworkId(playerNetworkId)
    {
    }

    auto GameAssignIdEvent::getClientNetworkId(void) const -> uint32_t
    {
        return this->_clientNetworkId;
    }

    auto GameAssignIdEvent::getPlayerNetworkId(void) const -> uint32_t
    {
        return this->_playerNetworkId;
    }
}
