/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** PowerUp
*/

#pragma once

#include <cstdint>

namespace wall_breaker::components
{
    enum class PowerUpType : uint8_t
    {
        LargerPaddle,
        SmallerPaddle,
        StickyPaddle
    };

    struct PowerUp
    {
        public:
            PowerUpType type;
    };
}
