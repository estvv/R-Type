/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyJoinAckPacket
*/

#pragma once

#include <cstdint>

#define MAX_PLAYERS 4

namespace rtype::network
{
    struct PlayerInfo
    {
        public:
            uint32_t networkId;
            uint8_t isReady;
            char username[32];
    };

    struct LobbyJoinAckPacket
    {
        public:
            uint8_t status;
            uint32_t ownerNetworkId;
            uint8_t lobbyId;
            uint8_t playerCount;
            PlayerInfo players[MAX_PLAYERS]; // include the joining player info as well
    };
}
