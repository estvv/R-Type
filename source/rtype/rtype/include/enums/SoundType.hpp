/*
** EPITECH PROJECT, 2026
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
        GAME_START = 2,
        BUTTON_CLICK = 3,
        NONE = 4
    };
}
