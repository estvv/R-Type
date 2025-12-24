/*
** EPITECH PROJECT, 2025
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
