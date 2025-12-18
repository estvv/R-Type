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
        CONNECT = 0x01,
        CONNECT_ACK = 0x02,
        DISCONNECT = 0x03,
        PING = 0x04,
        PONG = 0x05,
        CLIENT_ACTION = 0x06,

        READY = 0x10,
        START_GAME = 0x11,
        FINISHED_GAME = 0x12,
        UPDATE_METADATA = 0x13,
        SEND_MESSAGE = 0x14,

        SPAWN_ENTITY = 0x20,
        KILL_ENTITY = 0x21,
        COLLISION_ENTITY = 0x22,
        MOVE_ENTITY = 0x23
    };
}
