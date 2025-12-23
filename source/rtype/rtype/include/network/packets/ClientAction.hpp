/*
** EPITECH PROJECT, 2025
** R-Type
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
