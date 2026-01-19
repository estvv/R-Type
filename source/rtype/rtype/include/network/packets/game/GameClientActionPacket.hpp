/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameClientActionPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct GameClientActionPacket
    {
        public:
            uint32_t networkId;
            uint8_t gameAction;
            uint32_t sequenceId;
            float dt;
    };
}
