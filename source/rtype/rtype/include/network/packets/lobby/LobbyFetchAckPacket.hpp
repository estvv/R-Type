/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyFetchAckPacket
*/

#pragma once

#include <cstdint>

#define MAX_LOBBIES 10

namespace rtype::network
{
    struct LobbyFetchAckPacket
    {
        public:
            uint8_t lobbyCount;
    };
}
