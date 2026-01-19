/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkPongPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct NetworkPongPacket
    {
        public:
            uint8_t value;
    };
}
