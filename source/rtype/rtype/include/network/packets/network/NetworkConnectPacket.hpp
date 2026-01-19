/*
** EPITECH PROJECT, 2026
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
