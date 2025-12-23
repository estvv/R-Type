/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ConnectPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct ConnectPacket
    {
        public:
            uint8_t size;
            char username[32];
    };
}
