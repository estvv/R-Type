/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityCollisionPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct EntityCollisionPacket
    {
        public:
            uint32_t networkIdA;
            uint32_t networkIdB;
    };
}
