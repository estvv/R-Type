/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** MoveEntity
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct MoveEntityPacket
    {
        public:
            uint32_t networkId;
            uint16_t x;
            uint16_t y;
            int8_t vx;
            int8_t vy;
    };
}
