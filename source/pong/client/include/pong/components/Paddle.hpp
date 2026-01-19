/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** Paddle
*/

#pragma once

#include <cstdint>

namespace pong::components
{
    enum class PlayerID : uint8_t
    {
        PLAYER_1 = 0,
        PLAYER_2 = 1
    };

    struct Paddle
    {
        public:
            PlayerID id;
            float speed;
    };
}
