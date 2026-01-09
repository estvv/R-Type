/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Packets
*/

#pragma once

#include "network/Packets.hpp"

namespace rtype::network
{
    template <typename Packet>
    auto empty(void) -> Packet
    {
        Packet packet;

        memset(&packet, 0, sizeof(Packet));
        return packet;
    }
}
