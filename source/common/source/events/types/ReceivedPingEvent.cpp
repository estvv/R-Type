/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** PingEventType
*/

#include "events/types/PingEventType.hpp"

namespace events::types
{
    PingEventType::PingEventType(const network::NetworkData &data) :
        _data(data)
    {
    }

    auto PingEventType::getData(void) const -> network::NetworkData
    {
        return this->_data;
    }

    auto PingEventType::setData(const network::NetworkData &data) -> void
    {
        this->_data = data;
    }
}
