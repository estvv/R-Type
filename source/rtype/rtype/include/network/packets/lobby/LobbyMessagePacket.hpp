/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyMessagePacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    constexpr int MAX_MESSAGE_LENGTH = 256;

    struct LobbyMessagePacket
    {
        public:
            uint32_t playerNetworkId;
            char message[MAX_MESSAGE_LENGTH];
    };
}
