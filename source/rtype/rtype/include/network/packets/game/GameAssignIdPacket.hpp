/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameAssignIdPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct GameAssignIdPacket
    {
        public:
            uint32_t playerNetworkId;
    };
}
