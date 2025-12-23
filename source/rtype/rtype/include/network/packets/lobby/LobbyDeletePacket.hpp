/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyDeletePacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyDeletePacket
    {
        public:
            uint32_t networkId;
    };
}
