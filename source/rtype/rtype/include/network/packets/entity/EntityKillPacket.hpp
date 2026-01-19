/*
** EPITECH PROJECT, 2026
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
