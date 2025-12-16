/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MovementSystem
*/

#pragma once

#include "components/Controllable.hpp"
#include "components/Position.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "enums/EntityType.hpp"

namespace rtype::systems
{
    class MovementSystem
    {
        public:
            using Position = rtype::components::Position;
            using Velocity = rtype::components::Velocity;

            /**
             * @brief Construct a new Movement System object
             */
            MovementSystem() = default;

            /**
             * @brief Destroy the Movement System object
             */
            ~MovementSystem() = default;

            /**
             * @brief Update positions based on velocities
             *
             * @param r Registry containing entities and components
             * @param pos SparseArray of Position components
             * @param vel SparseArray of Velocity components
             */
            auto operator()(engine::ecs::Registry &, engine::ecs::SparseArray<Position> &pos, engine::ecs::SparseArray<Velocity> &vel, engine::ecs::SparseArray<components::Type> &types) -> void;
    };
}
