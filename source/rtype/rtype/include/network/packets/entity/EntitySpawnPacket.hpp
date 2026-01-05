/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntitySpawnPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct EntitySpawnPacket
    {
        public:
            uint32_t networkId;
            uint8_t ref;
            uint16_t x;
            uint16_t y;
            int8_t vx;
            int8_t vy;
    };
}
