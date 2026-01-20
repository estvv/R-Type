/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AISystem
*/

#pragma once

#include <cmath>
#include <vector>

#include "Timer.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "enums/EntityType.hpp"

#include "components/AIPattern.hpp"
#include "components/Hitbox.hpp"
#include "components/Life.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Range.hpp"
#include "components/Rate.hpp"
#include "components/Rectangle.hpp"
#include "components/Scroll.hpp"
#include "components/Speed.hpp"
#include "components/State.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"
#include "components/Weapon.hpp"

#include "managers/EventManager.hpp"

#include "events/entity/EntityUpdatePositionEvent.hpp"
#include "events/entity/EntityUpdateStateEvent.hpp"
#include "events/entity/EntityUpdateVelocityEvent.hpp"
#include "events/game/GameUpdateScrollEvent.hpp"

namespace server::systems
{
    struct VelocityUpdate
    {
            uint32_t networkId;
            int16_t vx;
            int16_t vy;
    };

    class AISystem
    {
        public:
            using Registry = engine::ecs::Registry;
            using Position = engine::components::Position;
            using Velocity = game::components::Velocity;
            using AIPattern = server::components::AIPattern;
            using Weapon = rtype::components::Weapon;
            using Speed = rtype::components::Speed;
            using Range = rtype::components::Range;
            using Rate = rtype::components::Rate;
            using Hitbox = rtype::components::Hitbox;
            using Scroll = engine::components::Scroll;
            using NetworkID = game::components::NetworkID;
            using Life = rtype::components::Life;
            using AIPatternType = server::components::AIPatternType;
            using State = engine::components::State;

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
             * @param ranges Sparse array of ranges
             * @param rates Sparse array of rates
             * @param hitboxes Sparse array of hitboxes
             * @param lives Sparse array of lives
             */
            auto operator()(Registry &r, engine::ecs::SparseArray<Position> &positions, engine::ecs::SparseArray<Velocity> &velocities, ::engine::ecs::SparseArray<AIPattern> &ais,
                            engine::ecs::SparseArray<Weapon> &weapons, engine::ecs::SparseArray<Speed> &speeds, engine::ecs::SparseArray<Range> &ranges, engine::ecs::SparseArray<Rate> &rates,
                            engine::ecs::SparseArray<Hitbox> &hitboxes, engine::ecs::SparseArray<Life> &lives, engine::ecs::SparseArray<State> &states) -> void;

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
             * @param updates Vector to store velocity updates
             */
            auto _updateVerticalPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, std::size_t entityId, float speed, std::vector<VelocityUpdate> &updates) -> void;

            /**
             * @brief Update shoot-on-sight pattern
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param weapon The weapon component
             * @param ai The AI pattern component
             */
            auto _updateShootOnSightPattern(engine::ecs::Registry &r, engine::components::Position &pos, rtype::components::Weapon &weapon, server::components::AIPattern &ai) -> void;

            /**
             * @brief Update tracker pattern
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param vel The velocity component
             * @param ai The AI pattern component
             * @param entityId The ID of the entity
             * @param speed The speed of the entity
             * @param dt The delta time since last update
             * @param updates Vector to store velocity updates
             */
            auto _updateTrackerPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, Range &range, Rate &rate, Hitbox &hitbox, std::size_t entityId, float speed, double dt,
                                       std::vector<VelocityUpdate> &updates, State &states) -> void;

            /**
             * @brief Update patrol attack pattern
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param vel The velocity component
             * @param ai The AI pattern component
             * @param entityId The ID of the entity
             * @param speed The speed of the entity
             */
            auto _updatePatrolAttackPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, std::size_t entityId, float speed) -> void;

            /**
             * @brief Update guard pattern
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param vel The velocity component
             * @param ai The AI pattern component
             * @param weapon The weapon component
             * @param entityId The ID of the entity
             * @param speed The speed of the entity
             */
            auto _updateGuardPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, Weapon &weapon, std::size_t entityId, float speed, double dt) -> void;

            /**
             * @brief Update boss pattern
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param vel The velocity component
             * @param ai The AI pattern component
             * @param weapon The weapon component
             * @param entityId The ID of the entity
             * @param speed The speed of the entity
             * @param isEnraged Whether the boss is in enraged mode
             */
            auto _updateBossPattern(Registry &r, Position &pos, Velocity &vel, AIPattern &ai, Weapon *weapon, std::size_t entityId, float speed, bool isEnraged) -> void;

            /**
             * @brief Find the nearest target within range
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param hitbox The hitbox component
             * @param range The range component
             * @param entityId The ID of the entity
             * @return Optional point of the nearest target
             */
            auto _findNearestTarget(Registry &r, Position &pos, Hitbox &hitbox, Range &range, std::size_t entityId) -> std::optional<engine::math::Point2D<int16_t>>;

            /**
             * @brief Apply tracker movement towards target
             *
             * @param r The ECS registry
             * @param pos The position component
             * @param vel The velocity component
             * @param rate The rate component
             * @param entityId The ID of the entity
             * @param speed The speed of the entity
             * @param target The target position
             * @param updates Vector to store velocity updates
             */
            auto _applyTracker(Registry &r, Position &pos, Velocity &vel, Rate &rate, std::size_t entityId, float speed, const engine::math::Point2D<int16_t> &target,
                               std::vector<VelocityUpdate> &updates) -> void;

            /**
             * @brief Shared pointer to the EventManager
             */
            std::shared_ptr<engine::managers::EventManager> _event;

            /**
             * @brief Timer for managing AI updates
             */
            engine::Timer _timer;

            /**
             * @brief Global accumulated time for synchronized patterns
             */
            double _globalTime = 0.0;

            /**
             * @brief Boss movement phase
             */
            double _bossPhase = 0.0;
    };
}
