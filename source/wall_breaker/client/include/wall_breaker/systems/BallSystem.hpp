/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** BallSystem
*/

#pragma once

#include <cstdlib>

#include "ecs/Entity.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Velocity.hpp"
#include "wall_breaker/components/Ball.hpp"
#include "wall_breaker/components/Brick.hpp"
#include "wall_breaker/components/Paddle.hpp"
#include "wall_breaker/components/PowerUp.hpp"

namespace wall_breaker::systems
{
    class BallSystem
    {
        public:
            /**
             * @brief Construct a new Ball System object
             */
            BallSystem() = default;

            /**
             * @brief Destroy the Ball System object
             */
            ~BallSystem() = default;

            /**
             * @brief Update the ball positions and handle collisions
             *
             * @param registry The ECS registry
             * @param balls Sparse array of Ball components
             * @param positions Sparse array of Position components
             * @param velocities Sparse array of Velocity components
             * @param rects Sparse array of Rectangle components
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<wall_breaker::components::Ball> &balls, engine::ecs::SparseArray<engine::components::Position> &positions,
                            engine::ecs::SparseArray<game::components::Velocity> &velocities, engine::ecs::SparseArray<engine::components::Rectangle> &rects) -> void;
    };
}
