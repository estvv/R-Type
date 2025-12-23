/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** StartGame
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    struct PlayerInfoPacket
    {
        public:
            uint32_t networkId;
            uint8_t size;
            uint8_t username[32];
    };

    struct StartGamePacket
    {
        public:
            uint32_t networkId;
            uint8_t numberOfPlayers;
            PlayerInfoPacket players[4];
    };
}
