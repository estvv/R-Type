/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** SendMessage
*/

#pragma once

#include <cstdint>

namespace rtype::network
{
    constexpr int MAX_MESSAGE_LENGTH = 256;

    struct SendMessagePacket
    {
        public:
            uint32_t playerNetworkId;
            uint8_t size;
            char message[MAX_MESSAGE_LENGTH];
    };
}
