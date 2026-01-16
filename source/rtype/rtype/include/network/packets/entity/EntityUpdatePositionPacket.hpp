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
            int16_t x;
            int16_t y;
            uint32_t lastProcessedInputId;
    };
}
