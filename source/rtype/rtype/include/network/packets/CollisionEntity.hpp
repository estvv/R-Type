/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** CollisionEntity
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct CollisionEntityPacket
    {
        public:
            uint32_t networkIdA;
            uint32_t networkIdB;
    };
}
