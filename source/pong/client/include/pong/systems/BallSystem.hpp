/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** BallSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Velocity.hpp"
#include "pong/components/Ball.hpp"
#include "pong/components/Paddle.hpp"

namespace pong::systems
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
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<pong::components::Ball> &balls, engine::ecs::SparseArray<engine::components::Position> &positions,
                            engine::ecs::SparseArray<game::components::Velocity> &velocities, engine::ecs::SparseArray<engine::components::Rectangle> &rects) -> void;
    };
}
