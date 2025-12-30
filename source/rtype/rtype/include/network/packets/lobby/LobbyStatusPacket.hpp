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
    struct PlayerInfo
    {
        public:
            uint32_t networkId;
            uint8_t isReady;
            char username[32];
    };

    struct MessageInfo
    {
        public:
            uint32_t senderNetworkId;
            char message[256];
    };

    struct LobbyStatusPacket
    {
        public:
            uint32_t ownerNetworkId;
            uint8_t lobbyId;
            uint8_t playerCount;
            PlayerInfo players[MAX_PLAYERS];
            uint8_t messageCount;
            MessageInfo messages[MAX_MESSAGES];
    };
}
