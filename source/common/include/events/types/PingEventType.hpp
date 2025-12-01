/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** PingEventType
*/

#pragma once

#include <string>
#include "network/NetworkData.hpp"

namespace events::types
{
    class PingEventType
    {
        public:
            PingEventType(const network::NetworkData &data);
            ~PingEventType() = default;

            auto getData(void) const -> network::NetworkData;

            auto setData(const network::NetworkData &data) -> void;

        private:
            network::NetworkData _data;
    };
}
