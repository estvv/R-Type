/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** AckConnectPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct AckConnectPacket
    {
        public:
            uint32_t networkId;
    };
}
