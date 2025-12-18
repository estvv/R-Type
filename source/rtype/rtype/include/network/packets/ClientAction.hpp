/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ClientActionPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct ClientActionPacket
    {
        public:
            uint32_t networkId;
            uint8_t gameAction;
    };
}
