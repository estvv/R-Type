/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** Paddle
*/

#pragma once

namespace pong::components
{
    enum class PlayerID {
        PLAYER_1, // Left, ZQSD
        PLAYER_2  // Right, Arrows
    };

    struct Paddle {
        PlayerID id;
        float speed;
    };
}
