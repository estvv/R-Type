/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Protocol
*/

#pragma once

#include <cstdint>

namespace rtype::protocol
{
    enum class OpCode : uint8_t
    {
        NONE = 0x00,
        CONNECT = 0x01,
        CONNECT_ACK = 0x02,
        DISCONNECT = 0x03,
        PING = 0x04,
        PONG = 0x05,
        INPUT = 0x06,
        SPAWN_ENTITY = 0x010,
        MOVE_ENTITY = 0x13
    };
}
