/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyCreateAckPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyCreateAckPacket
    {
        public:
            uint8_t status;
            uint32_t lobbyId;
    };
}
