/*
** EPITECH PROJECT, 2025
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
