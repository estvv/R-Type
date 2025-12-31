/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyPlayerPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyPlayerPacket
    {
        public:
            uint32_t networkId;
            uint8_t state;
            char username[32];
    };
}
