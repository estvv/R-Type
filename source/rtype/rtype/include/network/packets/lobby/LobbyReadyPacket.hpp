/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbyReadyPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyReadyPacket
    {
        public:
            uint32_t networkId;
            uint8_t isReady;
    };
}
