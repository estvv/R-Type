/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntitySpawnEvent
*/

#include "events/entity/EntitySpawnEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntitySpawnEvent &event) -> std::ostream &
    {
        return os << "EntitySpawnEvent { networkID: " << event.getNetworkId() << ", ref: " << static_cast<unsigned int>(event.getRef()) << " }";
    }

    EntitySpawnEvent::EntitySpawnEvent(enums::EventOrigin origin, uint32_t networkId, uint8_t ref) :
        Event(origin), _networkId(networkId), _ref(ref)
    {
    }

    auto EntitySpawnEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto EntitySpawnEvent::getRef(void) const -> uint8_t
    {
        return this->_ref;
    }
}
