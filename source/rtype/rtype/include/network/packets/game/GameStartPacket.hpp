/*
** EPITECH PROJECT, 2026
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
    };
}
