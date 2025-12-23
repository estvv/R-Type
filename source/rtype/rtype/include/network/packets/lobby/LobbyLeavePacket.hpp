/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** LobbyLeavePacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct LobbyLeavePacket
    {
        public:
            uint32_t networkId;
    };
}
