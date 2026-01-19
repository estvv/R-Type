/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameUpdateMetadataPacket
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct GameUpdateMetadataPacket
    {
        public:
            uint32_t playerNetworkId;
            uint32_t score;
            uint16_t latency;
            char username[32];
            int16_t life;
    };
}
