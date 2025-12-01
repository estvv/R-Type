/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** PongEventType
*/

#pragma once

#include <string>
#include "network/NetworkData.hpp"

namespace events::types
{
    class PongEventType
    {
        public:
            PongEventType(const network::NetworkData &data);

            ~PongEventType() = default;

            auto getData(void) const -> network::NetworkData;

            auto setData(const network::NetworkData &data) -> void;

        private:
            network::NetworkData _data;
    };
}
