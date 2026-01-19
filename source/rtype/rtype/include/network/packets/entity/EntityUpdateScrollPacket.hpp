/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityUpdateScrollPacket
*/

#pragma once

#include <cstdint>

struct EntityUpdateScrollPacket
{
    public:
        uint32_t networkId;
        float speed;
        float offset;
        float stopX;
};
