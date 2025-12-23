/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyCreatePacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyCreatePacket
    {
        public:
            uint32_t networkId;
            uint8_t maxPlayers;
            char name[32];
            char password[32];
    };
}
