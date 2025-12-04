/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PongEvent
*/

#include "events/PongEvent.hpp"

namespace rtype::events
{
    PongEvent::PongEvent(const NetworkData &data) :
        _data(data)
    {
    }

    auto PongEvent::getData(void) const -> NetworkData
    {
        return this->_data;
    }

    auto PongEvent::setData(const NetworkData &data) -> void
    {
        this->_data = data;
    }
}
