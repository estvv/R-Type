/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** OpCode
*/

#pragma once

#include <cstdint>

namespace enums
{
    enum class OpCode : uint8_t
    {
        NONE        = 0x00,
        CONNECT     = 0x01,
        CONNECT_ACK = 0x02,
        DISCONNECT  = 0x03,
        PING        = 0x04,
        PONG        = 0x05,

        NEW_ENTITY = 0x06,
        // MOVE_UP     = 0x10,
        // MOVE_DOWN   = 0x11,
        // MOVE_LEFT   = 0x12,
        // MOVE_RIGHT  = 0x13,
        // SHOOT       = 0x14,
        // NEW_ENTITY  = 0x40,
        // DEL_ENTITY  = 0x41,
        // UPDATE_POS  = 0x42
    };

}
