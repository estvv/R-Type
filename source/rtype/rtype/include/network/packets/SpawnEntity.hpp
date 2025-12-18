/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** SpawnEntity
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct SpawnEntityPacket
    {
        public:
            uint32_t networkId;
            uint8_t ref;
            uint16_t x;
            uint16_t y;
    };
}
