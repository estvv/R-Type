/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** KillEntity
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct KillEntityPacket
    {
        public:
            uint32_t networkId;
    };
}
