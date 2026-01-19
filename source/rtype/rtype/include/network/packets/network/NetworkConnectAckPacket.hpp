/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** NetworkConnectAckPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct NetworkConnectAckPacket
    {
        public:
            uint32_t networkId;
    };
}
