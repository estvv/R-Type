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
        MOVE_UP = 1,
        MOVE_DOWN = 2,
        MOVE_LEFT = 3,
        MOVE_RIGHT = 4,
        SHOOT = 5
    };
}
