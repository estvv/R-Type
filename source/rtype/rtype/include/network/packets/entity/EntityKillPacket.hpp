/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityKillPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct EntityKillPacket
    {
        public:
            uint32_t networkId;
    };
}
