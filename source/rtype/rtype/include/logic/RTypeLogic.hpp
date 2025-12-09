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
#include "events/InputEvent.hpp"

namespace rtype::logic
{
    const std::map<rtype::enums::GameAction, std::function<void(game::core::GameEngine &, const rtype::events::InputEvent &)>> RTypeActions = {
        {rtype::enums::GameAction::MOVE_UP, [](game::core::GameEngine &engine, const rtype::events::InputEvent &event) {
            engine.getEngine()->publish<rtype::events::MoveEntityEvent>({rtype::events::EventOrigin::LOCAL, event.getNetworkID(), 0.0F, -1.0F});
        }},
        {rtype::enums::GameAction::MOVE_DOWN, [](game::core::GameEngine &engine, const rtype::events::InputEvent &event) {
            engine.getEngine()->publish<rtype::events::MoveEntityEvent>({rtype::events::EventOrigin::LOCAL, event.getNetworkID(), 0.0F, 1.0F});
        }},
        {rtype::enums::GameAction::MOVE_LEFT, [](game::core::GameEngine &engine, const rtype::events::InputEvent &event) {
            engine.getEngine()->publish<rtype::events::MoveEntityEvent>({rtype::events::EventOrigin::LOCAL, event.getNetworkID(), -1.0F, 0.0F});
        }},
        {rtype::enums::GameAction::MOVE_RIGHT, [](game::core::GameEngine &engine, const rtype::events::InputEvent &event) {
            engine.getEngine()->publish<rtype::events::MoveEntityEvent>({rtype::events::EventOrigin::LOCAL, event.getNetworkID(), 1.0F, 0.0F});
        }}
    };

    /**
     * @brief Display event information in the logger
     *
     * @tparam EventType The type of the event
     * @param event The event to display
     */
    template <typename EventType>
    auto displayEvent(const EventType &event) -> void;

    /**
     * @brief Spawn an entity based on a SpawnEvent
     *
     * @param engine The game engine
     * @param event The spawn event
     * @return The spawned entity
     */
    auto onSpawnEntity(game::core::GameEngine &engine, rtype::events::SpawnEvent event) -> void;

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
    auto onInput(game::core::GameEngine &engine, const rtype::events::InputEvent &event) -> void;
}

#include "logic/RTypeLogic.tpp"
