/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ShootEvent
*/

#pragma once

#include "network/NetworkData.hpp"

namespace rtype::events
{
    class ShootEvent
    {
        public:
            using NetworkData = game::network::NetworkData;
            ShootEvent(const NetworkData &data) : _data(data) {}
            ~ShootEvent() = default;

            auto getData(void) const -> NetworkData { return this->_data; }
            auto setData(const NetworkData &data) -> void { this->_data = data; }

        private:
            NetworkData _data;
    };
}
