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
        NETWORK_CONNECT = 0x01,
        NETWORK_CONNECT_ACK = 0x02,
        NETWORK_DISCONNECT = 0x03,
        NETWORK_PING = 0x04,
        NETWORK_PONG = 0x05,

        LOBBY_FETCH = 0x10,
        LOBBY_FETCH_ACK = 0x11,
        LOBBY_CREATE = 0x12,
        LOBBY_CREATE_ACK = 0x13,
        LOBBY_DELETE = 0x14,
        LOBBY_JOIN = 0x15,
        LOBBY_JOIN_ACK = 0x16,
        LOBBY_LEAVE = 0x17,
        LOBBY_KICK = 0x18,
        LOBBY_PLAYER_JOINED = 0x19,
        LOBBY_PLAYER_LEFT = 0x1A,
        LOBBY_READY = 0x1B,
        LOBBY_MESSAGE = 0x1C,
        LOBBY_STATUS = 0x1D,

        GAME_START = 0x20,
        GAME_UPDATE_METADATA = 0x21,
        GAME_CLIENT_ACTION = 0x22,
        GAME_FINISHED = 0x23,

        ENTITY_SPAWN = 0x30,
        ENTITY_KILL = 0x31,
        ENTITY_MOVE = 0x32,
        ENTITY_COLLISION = 0x33,

        DEV_DIRECT_CONNECT = 0x90,
        DEV_GOD_MODE = 0x91,
        DEV_FREEZE_GAME = 0x92
    };
}
