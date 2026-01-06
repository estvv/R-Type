/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityUpdatePositionPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct EntityUpdatePositionPacket
    {
        public:
            uint32_t networkId;
            uint16_t x;
            uint16_t y;
    };
}
