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
            uint32_t ownerId;
            char name[32];
            uint8_t isPrivate;
            uint8_t currentPlayers;
    };
}
