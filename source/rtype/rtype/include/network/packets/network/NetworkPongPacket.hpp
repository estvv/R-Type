/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** PongPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct PongPacket
    {
        public:
            uint8_t value;
    };
}
