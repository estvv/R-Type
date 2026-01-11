/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AISystem
*/

#pragma once

#include <cmath>

#include "Timer.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "enums/EntityType.hpp"

#include "components/AIPattern.hpp"
#include "components/Hitbox.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Range.hpp"
#include "components/Rate.hpp"
#include "components/Speed.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"
#include "components/Weapon.hpp"

#include "managers/EventManager.hpp"

#include "events/entity/EntityUpdatePositionEvent.hpp"
#include "events/entity/EntityUpdateVelocityEvent.hpp"

namespace server::systems
{
    class AISystem
    {
        public:
            /**
             * @brief Construct a new AISystem object
             *
             * @param event Shared pointer to the EventManager
             */
            AISystem(const std::shared_ptr<engine::managers::EventManager> &event);

            /**
             * @brief Destroy the AISystem object
             */
            ~AISystem() = default;

            /**
             * @brief Process AI logic for entities
             *
             * @param r The ECS registry
             * @param positions Sparse array of positions
             * @param velocities Sparse array of velocities
             * @param ais Sparse array of AI patterns
             * @param weapons Sparse array of weapons
             * @param speeds Sparse array of speeds
             */
            void operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities,
                            engine::ecs::SparseArray<server::components::AIPattern> &ais, engine::ecs::SparseArray<rtype::components::Weapon> &weapons,
                            engine::ecs::SparseArray<rtype::components::Speed> &speeds, engine::ecs::SparseArray<rtype::components::Range> &ranges,
                            engine::ecs::SparseArray<rtype::components::Rate> &rates, engine::ecs::SparseArray<rtype::components::Hitbox> &hitboxes);

        private:
            /**
             * @brief Update vertical movement pattern
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param vel The velocity component
             * @param ai The AI pattern component
             * @param entityId The ID of the entity
             * @param speed The speed of the entity
             */
            void _updateVerticalPattern(engine::ecs::Registry &r, engine::components::Position &pos, game::components::Velocity &vel, server::components::AIPattern &ai, std::size_t entityId,
                                        float speed);

            /**
             * @brief Update shoot-on-sight pattern
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param weapon The weapon component
             */
            void _updateShootOnSightPattern(engine::ecs::Registry &r, engine::components::Position &pos, rtype::components::Weapon &weapon);

            /**
             * @brief Update tracker pattern
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param vel The velocity component
             * @param ai The AI pattern component
             * @param entityId The ID of the entity
             * @param speed The speed of the entity
             */
            void _updateTrackerPattern(engine::ecs::Registry &r, engine::components::Position &pos, game::components::Velocity &vel, rtype::components::Range &range, rtype::components::Rate &rate,
                                       rtype::components::Hitbox &hitbox, std::size_t entityId, float speed);

            /**
             * @brief Shared pointer to the EventManager
             */
            std::shared_ptr<engine::managers::EventManager> _event;

            /**
             * @brief Timer for managing AI updates
             */
            engine::Timer _timer;
    };
}
