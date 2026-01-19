/*
** EPITECH PROJECT, 2026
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
            uint32_t lobbyId;
    };
}
