/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameStartEvent
*/

#include "events/game/GameStartEvent.hpp"

namespace rtype::events
{
    GameStartEvent::GameStartEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t playerCounter) :
        Event(origin), _networkId(networkId), _playerCounter(playerCounter)
    {
    }

    auto GameStartEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto GameStartEvent::getPlayerCounter(void) const -> uint8_t
    {
        return this->_playerCounter;
    }
}
