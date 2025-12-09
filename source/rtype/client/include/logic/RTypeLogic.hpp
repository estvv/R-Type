/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** RTypeLogic
*/

#pragma once

#include "core/GameEngine.hpp"
#include "components/Position.hpp"
#include "components/NetworkID.hpp"
#include "events/SpawnEvent.hpp"

namespace rtype::logic
{
    auto logicSpawnEntity(game::core::GameEngine &engine, rtype::events::SpawnEvent event) -> engine::ecs::Entity;
}
