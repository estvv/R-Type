/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** MovementSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "enums/States.hpp"

#include "Timer.hpp"

#include "components/Controllable.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Scroll.hpp"
#include "components/State.hpp"
#include "components/Velocity.hpp"
#include "components/Viewport.hpp"

namespace rtype::systems
{
    class MovementSystem
    {
        public:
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
            auto operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &pos, engine::ecs::SparseArray<game::components::Velocity> &vel,
                            engine::ecs::SparseArray<engine::components::State> &states) -> void;

        private:
            /**
             * @brief Timer to track time between updates
             */
            engine::Timer _timer;
    };
}
