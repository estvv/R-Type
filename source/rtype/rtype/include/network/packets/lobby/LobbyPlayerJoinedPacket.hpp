/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyPlayerJoinedPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyPlayerJoinedPacket
    {
        public:
            uint32_t networkId;
            char username[32];
    };
}
