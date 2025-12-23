/*
** EPITECH PROJECT, 2025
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
