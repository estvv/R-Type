/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** TrackerSystem
*/

#pragma once

#include <cmath>
#include <vector>

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Tracker.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"

#include "enums/EntityType.hpp"
#include "enums/EventOrigin.hpp"

#include "managers/EventManager.hpp"

#include "events/Events.hpp"

namespace server::systems
{
    /**
     * @brief System that manages tracking components
     */
    class TrackerSystem
    {
        public:
            using Registry = engine::ecs::Registry;
            using Position = engine::components::Position;
            using Velocity = game::components::Velocity;
            using Tracker = rtype::components::Tracker;
            using NetworkID = game::components::NetworkID;

            /**
             * @brief Construct a new TrackerSystem object
             *
             * @param event Shared pointer to the EventManager
             */
            TrackerSystem(const std::shared_ptr<engine::managers::EventManager> &event);

            /**
             * @brief Destroy the TrackerSystem object
             */
            ~TrackerSystem() = default;

            /**
             * @brief Update the positions of entities with Tracker components
             *
             * @param registry The ECS registry
             * @param pos Position components
             * @param vel Velocity components
             * @param tracker Tracker components
             */
            auto operator()(Registry &r, engine::ecs::SparseArray<Position> &positions, engine::ecs::SparseArray<Velocity> &velocities, engine::ecs::SparseArray<Tracker> &trackers, engine::ecs::SparseArray<NetworkID> &networkIDs) -> void;

        private:
            /**
             * @brief Shared pointer to the EventManager
             */
            std::shared_ptr<engine::managers::EventManager> _event;
    };
}
