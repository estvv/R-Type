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
            char username[32];
    };
}
