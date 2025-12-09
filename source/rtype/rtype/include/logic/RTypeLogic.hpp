/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** RTypeLogic
*/

#pragma once

#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "core/GameEngine.hpp"
#include "events/SpawnEvent.hpp"

namespace rtype::logic
{
    /**
     * @brief Spawn an entity based on a SpawnEvent
     *
     * @param engine The game engine
     * @param event The spawn event
     * @return The spawned entity
     */
    auto logicSpawnEntity(game::core::GameEngine &engine, rtype::events::SpawnEvent event) -> void;
}
