/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** EntityUpdateStateEvent
*/

#include "events/entity/EntityUpdateStateEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const EntityUpdateStateEvent &event) -> std::ostream &
    {
        return os << "EntityUpdateStateEvent { networkId: " << event.getNetworkId() << ", state: " << static_cast<int>(event.getState()) << " }";
    }

    EntityUpdateStateEvent::EntityUpdateStateEvent(enums::EventOrigin origin, uint32_t networkId, enums::STATE_TYPE state) :
        events::Event(origin), _networkId(networkId), _state(state)
    {
    }

    auto EntityUpdateStateEvent::getNetworkId(void) const -> uint32_t
    {
        return this->_networkId;
    }

    auto EntityUpdateStateEvent::getState(void) const -> enums::STATE_TYPE
    {
        return this->_state;
    }
}
