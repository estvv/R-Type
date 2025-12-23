/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ReadyPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct ReadyPacket
    {
        public:
            uint32_t networkId;
            uint8_t isReady;
    };
}
