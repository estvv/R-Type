/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyJoinPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyJoinPacket
    {
        public:
            uint32_t networkId;
            uint32_t lobbyId;
            char password[32];
    };
}
