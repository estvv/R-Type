/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Packets
*/

#pragma once

#include "network/packets/Connect.hpp"
#include "network/packets/AckConnect.hpp"
#include "network/packets/Disconnect.hpp"
#include "network/packets/Ping.hpp"
#include "network/packets/Pong.hpp"
#include "network/packets/ClientAction.hpp"

#include "network/packets/Ready.hpp"
#include "network/packets/StartGame.hpp"
#include "network/packets/FinishedGame.hpp"
#include "network/packets/UpdateMetadata.hpp"
#include "network/packets/SendMessage.hpp"

#include "network/packets/SpawnEntity.hpp"
#include "network/packets/KillEntity.hpp"
#include "network/packets/CollisionEntity.hpp"
#include "network/packets/MoveEntity.hpp"

namespace rtype::network
{
    template <typename Packet>
    auto empty(void) -> Packet;
}

#include "network/Packets.tpp"
