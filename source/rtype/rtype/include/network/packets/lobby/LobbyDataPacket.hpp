/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyDataPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyDataPacket
    {
        public:
            uint32_t lobbyId;
            char lobbyName[32];
            uint8_t isPrivate;
            uint32_t ownerNetworkId;
            uint8_t currentPlayers;
    };
}
