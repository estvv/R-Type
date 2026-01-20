/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Events
*/

#pragma once

// Network Events
#include "events/network/NetworkConnectAckEvent.hpp"
#include "events/network/NetworkConnectEvent.hpp"
#include "events/network/NetworkDisconnectEvent.hpp"
#include "events/network/NetworkPingEvent.hpp"
#include "events/network/NetworkPongEvent.hpp"

// Lobby Events
#include "events/lobby/LobbyCreateAckEvent.hpp"
#include "events/lobby/LobbyCreateEvent.hpp"
#include "events/lobby/LobbyDataEvent.hpp"
#include "events/lobby/LobbyDeleteEvent.hpp"
#include "events/lobby/LobbyFetchEvent.hpp"
#include "events/lobby/LobbyJoinAckEvent.hpp"
#include "events/lobby/LobbyJoinEvent.hpp"
#include "events/lobby/LobbyKickEvent.hpp"
#include "events/lobby/LobbyLeaveEvent.hpp"
#include "events/lobby/LobbyMessageEvent.hpp"
#include "events/lobby/LobbyPlayerEvent.hpp"
#include "events/lobby/LobbyReadyEvent.hpp"

// Leaderboard Events
#include "events/leaderboard/LeaderboardDataEvent.hpp"
#include "events/leaderboard/LeaderboardFetchEvent.hpp"

// Game Events
#include "events/game/GameAssignIdEvent.hpp"
#include "events/game/GameClientActionEvent.hpp"
#include "events/game/GameFinishedEvent.hpp"
#include "events/game/GameSoundEvent.hpp"
#include "events/game/GameStartEvent.hpp"
#include "events/game/GameUpdateMetadataEvent.hpp"
#include "events/game/GameUpdateScrollEvent.hpp"

// Entity Events
#include "events/entity/EntityCollisionEvent.hpp"
#include "events/entity/EntityKillEvent.hpp"
#include "events/entity/EntitySpawnEvent.hpp"
#include "events/entity/EntityUpdatePositionEvent.hpp"
#include "events/entity/EntityUpdateRectangleEvent.hpp"
#include "events/entity/EntityUpdateScrollEvent.hpp"
#include "events/entity/EntityUpdateStateEvent.hpp"
#include "events/entity/EntityUpdateVelocityEvent.hpp"

// UI Events
#include "events/ui/UIActionEvent.hpp"
#include "events/ui/UIButtonExitEvent.hpp"

// Dev Events
#include "events/dev/DevDirectConnectEvent.hpp"
