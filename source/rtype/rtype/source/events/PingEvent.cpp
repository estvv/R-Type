/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PingEvent
*/

#include "events/PingEvent.hpp"

namespace rtype::events
{
    PingEvent::PingEvent(const NetworkData &data) :
        _data(data)
    {
    }

    auto PingEvent::getData(void) const -> NetworkData
    {
        return this->_data;
    }

    auto PingEvent::setData(const NetworkData &data) -> void
    {
        this->_data = data;
    }
}
