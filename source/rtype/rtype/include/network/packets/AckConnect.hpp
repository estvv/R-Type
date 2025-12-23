/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AckConnectPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct AckConnectPacket
    {
        public:
            uint32_t networkId;
    };
}
