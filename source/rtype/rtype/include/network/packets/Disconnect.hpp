/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** DisconnectPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct DisconnectPacket
    {
        public:
            uint32_t networkId;
    };
}
