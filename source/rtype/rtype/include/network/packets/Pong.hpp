/*
** EPITECH PROJECT, 2025
** mirror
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
