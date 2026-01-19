/*
** EPITECH PROJECT, 2026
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
            uint32_t kickedNetworkId;
    };
}
