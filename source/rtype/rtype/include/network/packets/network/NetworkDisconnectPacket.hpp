/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkDisconnectPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct NetworkDisconnectPacket
    {
        public:
            uint32_t networkId;
    };
}
