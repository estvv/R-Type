/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyStatusPacket
*/

#pragma once

#include <cstdint>

#define MAX_PLAYERS 4
#define MAX_MESSAGES 500

namespace rtype::network
{
    struct LobbyStatusPacket
    {
        public:
            uint32_t lobbyId;
            char lobbyName[32];
            uint8_t isPrivate;
            uint32_t ownerNetworkId;
            uint8_t currentPlayers;
    };
}
