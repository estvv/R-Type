/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeLogic.hpp
*/

#pragma once

#include <algorithm>
#include <optional>

#include "core/GameEngine.hpp"
#include "ecs/Zipper.hpp"

#include "components/Controllable.hpp"
#include "components/Damage.hpp"
#include "components/Hitbox.hpp"
#include "components/Life.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Scroll.hpp"
#include "components/Speed.hpp"
#include "components/State.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"
#include "components/Weapon.hpp"

#include "events/Events.hpp"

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
    auto findEntityByNetworkID(engine::ecs::Registry &registry, uint32_t targetNetID) -> engine::ecs::Entity;

    /**
     * @brief Handle an GameClientAction event
     *
     * @param engine The game engine
     * @param event The GameClientAction event
     */
    auto onMoveClientAction(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::GameClientActionEvent &event) -> void;

    /**
     * @brief Spawn an entity based on a SpawnEvent
     *
     * @param engine The game engine
     * @param event The entity spawn event
     */
    auto onEntitySpawn(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntitySpawnEvent &event) -> void;

    /**
     * @brief Handle collisions based on a EntityCollisionEvent
     *
     * @param engine The game engine
     * @param event The entity collision event
     */
    auto onEntityCollision(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityCollisionEvent &event) -> bool;

    /**
     * @brief Kill an entity based on a EntityKillEvent
     *
     * @param engine The game engine
     * @param event The entity kill event
     */
    auto onEntityKill(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityKillEvent &event) -> void;

    /**
     * @brief Move an entity based on a EntityUpdatePositionEvent
     *
     * @param engine The game engine
     * @param event The entity update position event
     */
    auto onEntityUpdatePosition(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdatePositionEvent &event) -> void;

    /**
     * @brief Move an entity based on a EntityUpdateVelocityEvent
     *
     * @param engine The game engine
     * @param event The entity update velocity event
     */
    auto onEntityUpdateVelocity(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateVelocityEvent &event) -> void;

    /**
     * @brief Update an entity's scroll based on a EntityUpdateScrollEvent
     *
     * @param engine The game engine
     * @param event The entity update scroll event
     */
    auto onEntityUpdateScroll(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateScrollEvent &event) -> void;

    /**
     * @brief Update an entity's rectangle based on a EntityUpdateRectangleEvent
     *
     * @param engine The game engine
     * @param event The entity update rectangle event
     */
    auto onEntityUpdateRectangle(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateRectangleEvent &event) -> void;

    /**
     * @brief Update an entity's state based on a EntityUpdateStateEvent
     *
     * @param engine The game engine
     * @param event The entity update state event
     */
    auto onEntityUpdateState(const std::shared_ptr<game::core::GameEngine> &engine, const rtype::events::EntityUpdateStateEvent &event) -> void;
}

#include "logic/RTypeLogic.tpp"
