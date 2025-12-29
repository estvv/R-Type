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
        SHOOT,
        EXPLOSION,
        GAME_START,
        BUTTON_CLICK,
        NONE
    };
}
