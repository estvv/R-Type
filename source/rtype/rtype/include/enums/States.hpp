/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** States
*/

#pragma once

#include <cstdint>

namespace rtype::enums
{
    enum STATE_TYPE : std::uint8_t
    {
        DEFAULT = 0,
        STRAIGHT_DEFAULT = 1,
        DIAG_DEFAULT = 2,
        IDLE = 3,
        MOVING = 4,
        ATTACKING = 5,
        DYING = 6,
        INVINCIBLE = 7
    };
}
