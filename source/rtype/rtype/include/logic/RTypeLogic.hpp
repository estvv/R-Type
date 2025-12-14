/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeLogic.hpp
*/

#pragma once

#include "core/GameEngine.hpp"
#include "ecs/Zipper.hpp"

#include "components/Collider.hpp"
#include "components/Controllable.hpp"
#include "components/Damage.hpp"
#include "components/Life.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"
#include "components/Weapon.hpp"
#include "core/GameEngine.hpp"
#include "ecs/Zipper.hpp"
#include "events/CollisionEvent.hpp"
#include "events/InputEvent.hpp"
#include "events/KillEntityEvent.hpp"
#include "events/MoveEntityEvent.hpp"
#include "events/SpawnEvent.hpp"

namespace rtype::logic
{
    /**
     * @brief Display event information in the logger
     *
     * @tparam EventType The type of the event
     * @param event The event to display
     */
    template <typename EventType>
    auto displayEvent(const EventType &event) -> void;

    /**
     * @brief Find an entity by its NetworkID
     *
     * @param registry The ECS registry
     * @param targetNetID The target NetworkID to find
     * @return The entity with the specified NetworkID
     */
    auto findEntityByNetworkID(engine::ecs::Registry &registry, int targetNetID) -> engine::ecs::Entity;

    /**
     * @brief Spawn an entity based on a SpawnEvent
     *
     * @param engine The game engine
     * @param event The spawn event
     * @return The spawned entity
     */
    auto onSpawnEntity(game::core::GameEngine &engine, rtype::events::SpawnEvent event) -> void;

    /**
     * @brief Kill an entity based on a KillEntityEvent
     *
     * @param engine The game engine
     * @param event The kill entity event
     */
    auto onKillEntity(game::core::GameEngine &engine, const rtype::events::KillEntityEvent &event) -> void;

    /**
     * @brief Move an entity based on a MoveEntityEvent
     *
     * @param engine The game engine
     * @param event The move entity event
     * @return The moved entity
     */
    auto onMoveEntity(game::core::GameEngine &engine, rtype::events::MoveEntityEvent event) -> void;

    /**
     * @brief Handle an input event
     *
     * @param engine The game engine
     * @param event The input event
     */
    auto onMoveInput(game::core::GameEngine &engine, const rtype::events::InputEvent &event) -> void;

    /**
     * @brief Handle collisions based on a CollisionEvent
     *
     * @param engine The game engine
     * @param event The collision event
     */
    auto onCollision(game::core::GameEngine &engine, const rtype::events::CollisionEvent &event) -> void;

    /**
     * @brief Handle damage application on COLLISION event
     *
     * @param engine The game engine
     * @param event The CollisionEvent
     */
    auto onDamage(game::core::GameEngine &engine, const rtype::events::CollisionEvent &event) -> void;
}

#include "logic/RTypeLogic.tpp"
