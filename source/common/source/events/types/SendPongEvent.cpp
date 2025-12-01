/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** PongEventType
*/

#include "events/types/PongEventType.hpp"

namespace events::types
{
    PongEventType::PongEventType(const network::NetworkData &data) :
        _data(data)
    {
    }

    auto PongEventType::getData(void) const -> network::NetworkData
    {
        return this->_data;
    }

    auto PongEventType::setData(const network::NetworkData &data) -> void
    {
        this->_data = data;
    }
}
