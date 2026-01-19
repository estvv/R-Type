/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** EntityUpdateStatePacket
*/

#pragma once

#include <cstdint>

struct EntityUpdateStatePacket
{
    public:
        uint32_t networkId;
        uint8_t state;
};
