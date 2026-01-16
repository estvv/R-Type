/*
** EPITECH PROJECT, 2025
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
            uint8_t sceneId;
    };
}
