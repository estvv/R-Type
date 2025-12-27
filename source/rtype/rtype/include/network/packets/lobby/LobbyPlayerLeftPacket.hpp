/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyPlayerLeftPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyPlayerLeftPacket
    {
        public:
            uint32_t networkId;
    };
}
