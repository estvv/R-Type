/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityMovePacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct EntityMovePacket
    {
        public:
            uint32_t networkId;
            uint16_t x;
            uint16_t y;
            int8_t vx;
            int8_t vy;
    };
}
