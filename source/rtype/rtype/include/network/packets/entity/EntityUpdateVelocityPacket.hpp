/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityUpdateVelocityPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct EntityUpdateVelocityPacket
    {
        public:
            uint32_t networkId;
            int16_t vx;
            int16_t vy;
    };
}
