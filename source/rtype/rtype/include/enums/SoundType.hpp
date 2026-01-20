/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** SoundType
*/

#pragma once
#include <cstdint>

namespace rtype::enums
{
    enum class SoundType : std::uint8_t
    {
        SHOOT = 0,
        EXPLOSION = 1,
        POWER_UP = 2,
        LOSE = 3,
        WIN = 4,
        BOSS = 5,
        NONE = 6
    };
}
