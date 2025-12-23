/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyAvailablePacket
*/

#pragma once

#include <cstdint>

#define MAX_LOBBIES 10

namespace rtype::network
{
    struct LobbyInfoPacket
    {
        public:
            uint8_t id;
            char name[32];
            uint8_t isPrivate;
            uint8_t currentPlayers;
            uint8_t maxPlayers;
    };

    struct LobbyAvailablePacket
    {
        public:
            uint8_t lobbyCount;
            LobbyInfoPacket lobbies[MAX_LOBBIES];
    };
}
