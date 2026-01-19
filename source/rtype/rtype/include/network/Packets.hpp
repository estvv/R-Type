/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Packets
*/

#pragma once

// Network Packets
#include "network/packets/network/NetworkConnectAckPacket.hpp"
#include "network/packets/network/NetworkConnectPacket.hpp"
#include "network/packets/network/NetworkDisconnectPacket.hpp"
#include "network/packets/network/NetworkPingPacket.hpp"
#include "network/packets/network/NetworkPongPacket.hpp"

// Lobby Packets
#include "network/packets/lobby/LobbyCreateAckPacket.hpp"
#include "network/packets/lobby/LobbyCreatePacket.hpp"
#include "network/packets/lobby/LobbyDataPacket.hpp"
#include "network/packets/lobby/LobbyDeletePacket.hpp"
#include "network/packets/lobby/LobbyFetchPacket.hpp"
#include "network/packets/lobby/LobbyJoinAckPacket.hpp"
#include "network/packets/lobby/LobbyJoinPacket.hpp"
#include "network/packets/lobby/LobbyKickPacket.hpp"
#include "network/packets/lobby/LobbyLeavePacket.hpp"
#include "network/packets/lobby/LobbyMessagePacket.hpp"
#include "network/packets/lobby/LobbyPlayerPacket.hpp"
#include "network/packets/lobby/LobbyReadyPacket.hpp"

// Leaderboard Packets
#include "network/packets/leaderboard/LeaderboardDataPacket.hpp"
#include "network/packets/leaderboard/LeaderboardFetchPacket.hpp"

// Game Packets
#include "network/packets/game/GameAssignIdPacket.hpp"
#include "network/packets/game/GameClientActionPacket.hpp"
#include "network/packets/game/GameFinishedPacket.hpp"
#include "network/packets/game/GameStartPacket.hpp"
#include "network/packets/game/GameUpdateMetadataPacket.hpp"
#include "network/packets/game/GameUpdateScrollPacket.hpp"

// Entity Packets
#include "network/packets/entity/EntityCollisionPacket.hpp"
#include "network/packets/entity/EntityKillPacket.hpp"
#include "network/packets/entity/EntitySpawnPacket.hpp"
#include "network/packets/entity/EntityUpdatePositionPacket.hpp"
#include "network/packets/entity/EntityUpdateRectanglePacket.hpp"
#include "network/packets/entity/EntityUpdateScrollPacket.hpp"
#include "network/packets/entity/EntityUpdateStatePacket.hpp"
#include "network/packets/entity/EntityUpdateVelocityPacket.hpp"

// Dev Packets
#include "network/packets/dev/DevDirectConnectPacket.hpp"

namespace rtype::network
{
    template <typename Packet>
    auto empty(void) -> Packet;
}

#include "network/Packets.tpp"
