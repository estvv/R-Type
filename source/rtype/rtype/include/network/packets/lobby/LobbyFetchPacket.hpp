/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyFetchPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyFetchPacket
    {
        public:
            uint32_t networkId;
    };
}
