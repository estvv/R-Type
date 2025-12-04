/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityType
*/

#pragma once

#include <cstdint>

namespace rtype::enums
{
    enum class EntityType : uint8_t
    {
        PLAYER = 0x01,
        WALL   = 0x02
    };
}
