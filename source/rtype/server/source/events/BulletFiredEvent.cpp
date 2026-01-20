/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** BulletFiredEvent
*/

#include "events/BulletFiredEvent.hpp"

namespace server::events
{
    BulletFiredEvent::BulletFiredEvent(uint32_t bulletId, uint32_t ownerId) :
        rtype::events::Event(rtype::enums::EventOrigin::LOCAL), _bulletId(bulletId), _ownerId(ownerId)
    {
    }

    auto BulletFiredEvent::getBulletId(void) const -> uint32_t
    {
        return _bulletId;
    }

    auto BulletFiredEvent::getOwnerId(void) const -> uint32_t
    {
        return _ownerId;
    }
}
