/*
** EPITECH PROJECT, 2026
** R-Type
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
