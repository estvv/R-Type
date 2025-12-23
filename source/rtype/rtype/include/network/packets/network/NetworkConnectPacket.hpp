/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkConnectPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct NetworkConnectPacket
    {
        public:
            uint8_t size;
            char username[32];
    };
}
