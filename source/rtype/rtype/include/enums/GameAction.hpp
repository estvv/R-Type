/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameAction
*/

#pragma once

#include <cstdint>
#include <ostream>

namespace rtype::enums
{
    enum class GameAction : std::uint8_t
    {
        IDLE = 0,
        MOVE_UP = 1,
        MOVE_DOWN = 2,
        MOVE_LEFT = 3,
        MOVE_RIGHT = 4,
        SHOOT = 5
    };

    inline auto operator<<(std::ostream &os, const GameAction &action) -> std::ostream &
    {
        switch (action) {
            case GameAction::IDLE:
                return os << "IDLE";
            case GameAction::MOVE_UP:
                return os << "MOVE_UP";
            case GameAction::MOVE_DOWN:
                return os << "MOVE_DOWN";
            case GameAction::MOVE_LEFT:
                return os << "MOVE_LEFT";
            case GameAction::MOVE_RIGHT:
                return os << "MOVE_RIGHT";
            case GameAction::SHOOT:
                return os << "SHOOT";
            default:
                return os << "UNKNOWN_ACTION";
        }
    }
}
