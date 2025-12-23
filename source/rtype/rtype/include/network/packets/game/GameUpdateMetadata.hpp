/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameUpdateMetadata
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct GameUpdateMetadata
    {
        public:
            uint32_t playerNetworkId;
            uint32_t score;
            uint16_t latency;
    };
}
