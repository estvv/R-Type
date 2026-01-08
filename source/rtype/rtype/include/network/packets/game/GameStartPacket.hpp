/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameStartPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct GameStartPacket
    {
        public:
            uint8_t mapId;
            uint32_t playerControllableNetworkId;
    };
}
