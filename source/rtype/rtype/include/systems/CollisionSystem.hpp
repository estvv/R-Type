/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionSystem
*/

#pragma once

#include <iostream>

#include "components/Collider.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Scale.hpp"

#include "core/Engine.hpp"

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "events/CollisionEntityEvent.hpp"

namespace rtype::systems
{
    class CollisionSystem
    {
        public:
            using Registry = engine::ecs::Registry;
            using Position = rtype::components::Position;
            using Collider = rtype::components::Collider;
            using NetworkID = game::components::NetworkID;
            using Scale = game::components::Scale;

            /**
             * @brief Construct a new Collision System object
             */
            CollisionSystem(engine::core::Engine &eng);

            /**
             * @brief Destroy the Collision System object
             */
            ~CollisionSystem() = default;

            /**
             * @brief Update the Collision System
             *
             * @param r
             * @param pos
             * @param col
             */
            auto operator()(Registry &, engine::ecs::SparseArray<rtype::components::Position> &pos, engine::ecs::SparseArray<rtype::components::Collider> &col,
                            engine::ecs::SparseArray<NetworkID> &netIds, engine::ecs::SparseArray<Scale> &scales) -> void;

        private:
            /**
             * @brief Reference to the engine
             */
            engine::core::Engine *_eng;

            /**
             * @brief
             *
             * @param posA
             * @param colA
             * @param posB
             * @param colB
             * @return true
             * @return false
             */
            auto _isColliding(const Position &posA, const Collider &colA, float scaleA, const Position &posB, const Collider &colB, float scaleB) -> bool;
    };
}
