/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameUpdateScrollPacket
*/

#pragma once

namespace rtype::network
{
    struct GameUpdateScrollPacket
    {
        public:
            float speed;
            float offset;
    };
}
