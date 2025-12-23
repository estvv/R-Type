/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** UpdateMetadata
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct UpdateMetadataPacket
    {
        public:
            uint32_t playerNetworkId;
            uint32_t score;
            uint16_t latency;
    };
}
