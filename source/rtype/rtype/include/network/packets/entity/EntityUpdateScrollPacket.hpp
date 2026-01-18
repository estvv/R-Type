/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** EntityUpdateScrollPacket
*/

#pragma once

struct EntityUpdateScrollPacket
{
    public:
        uint32_t networkId;
        float speed;
        float offset;
        float stopX;
};
