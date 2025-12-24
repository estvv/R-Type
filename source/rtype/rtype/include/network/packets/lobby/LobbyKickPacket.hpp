/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyKickPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyKickPacket
    {
        public:
            uint32_t ownerNetworkId;
            uint32_t kickedNetworkId;
    };
}
