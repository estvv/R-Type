/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameFinishedPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct GameFinishedPacket
    {
        public:
            uint8_t isWin;
    };
}
