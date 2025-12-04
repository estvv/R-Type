/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameAction
*/

#pragma once

#include <cstdint>

namespace rtype::enums
{
    enum class GameAction : std::uint8_t
    {
        MOVE_UP,
        MOVE_DOWN,
        MOVE_LEFT,
        MOVE_RIGHT,
        SHOOT
    };
}
