/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyJoinAckPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyJoinAckPacket
    {
        public:
            uint8_t status;
    };
}
