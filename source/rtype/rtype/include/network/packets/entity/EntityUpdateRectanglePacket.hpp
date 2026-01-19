/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityUpdateRectanglePacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct EntityUpdateRectanglePacket
    {
        public:
            uint32_t networkId;
            int16_t w;
            int16_t h;
    };
}
