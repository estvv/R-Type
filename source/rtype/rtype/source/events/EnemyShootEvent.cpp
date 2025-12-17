/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EnemyShootEvent.cpp
*/

#include "events/EnemyShootEvent.hpp"

namespace rtype::events
{
    EnemyShootEvent::EnemyShootEvent(EventOrigin origin, int shooterNetworkId) :
        Event(origin), _shooterNetworkId(shooterNetworkId)
    {
    }

    auto EnemyShootEvent::getShooterNetworkId() const -> int
    {
        return this->_shooterNetworkId;
    }
}
