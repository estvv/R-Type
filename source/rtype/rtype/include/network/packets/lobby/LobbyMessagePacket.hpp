/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyMessagePacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyMessagePacket
    {
        public:
            uint32_t networkId;
            char message[256];
    };
}
