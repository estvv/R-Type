/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeLogic.hpp
*/

#pragma once

#include "components/Controllable.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "core/GameEngine.hpp"
#include "ecs/Zipper.hpp"
#include "events/MoveEntityEvent.hpp"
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

    /**
     * @brief Move an entity based on a MoveEntityEvent
     *
     * @param engine The game engine
     * @param event The move entity event
     * @return The moved entity
     */
    auto logicMoveEntity(game::core::GameEngine &engine, rtype::events::MoveEntityEvent event) -> void;
}
