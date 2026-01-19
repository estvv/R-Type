/*
** EPITECH PROJECT, 2026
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
        NETWORK_ALIVE = 0x06,

        LEADERBOARD_FETCH = 0x10,
        LEADERBOARD_DATA = 0x11,

        LOBBY_FETCH = 0x20,
        LOBBY_DATA = 0x21,
        LOBBY_CREATE = 0x22,
        LOBBY_CREATE_ACK = 0x23,
        LOBBY_DELETE = 0x24,
        LOBBY_JOIN = 0x25,
        LOBBY_JOIN_ACK = 0x26,
        LOBBY_LEAVE = 0x27,
        LOBBY_KICK = 0x28,
        LOBBY_PLAYER = 0x29,
        LOBBY_READY = 0x2A,
        LOBBY_MESSAGE = 0x2B,

        GAME_START = 0x30,
        GAME_UPDATE_METADATA = 0x31,
        GAME_CLIENT_ACTION = 0x32,
        GAME_FINISHED = 0x33,
        GAME_UPDATE_SCROLL = 0x34,
        GAME_ASSIGN_ID = 0x35,

        ENTITY_SPAWN = 0x40,
        ENTITY_COLLISION = 0x41,
        ENTITY_KILL = 0x42,
        ENTITY_UPDATE_POSITION = 0x43,
        ENTITY_UPDATE_VELOCITY = 0x44,
        ENTITY_UPDATE_RECTANGLE = 0x45,
        ENTITY_UPDATE_SCROLL = 0x46,
        ENTITY_UPDATE_STATE = 0x47,

        DEV_DIRECT_CONNECT = 0x90,
        DEV_GOD_MODE = 0x91,
        DEV_FREEZE_GAME = 0x92
    };
}
