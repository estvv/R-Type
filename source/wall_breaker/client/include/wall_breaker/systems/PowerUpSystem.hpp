/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** PowerUpSystem
*/

#pragma once

#include "ecs/Entity.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Velocity.hpp"
#include "wall_breaker/components/Paddle.hpp"
#include "wall_breaker/components/PowerUp.hpp"

namespace wall_breaker::systems
{
    class PowerUpSystem
    {
        public:
            /**
             * @brief Construct a new Power Up System object
             */
            PowerUpSystem() = default;

            /**
             * @brief Destroy the Power Up System object
             */
            ~PowerUpSystem() = default;

            /**
             * @brief Update the power-up positions and apply effects on paddle collision
             *
             * @param registry The ECS registry
             * @param powerups Sparse array of PowerUp components
             * @param positions Sparse array of Position components
             * @param velocities Sparse array of Velocity components
             * @param rects Sparse array of Rectangle components
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<wall_breaker::components::PowerUp> &powerups, engine::ecs::SparseArray<engine::components::Position> &positions,
                            engine::ecs::SparseArray<game::components::Velocity> &velocities, engine::ecs::SparseArray<engine::components::Rectangle> &rects) -> void;

        private:
            /**
             * @brief Apply the power-up effect to the paddle
             *
             * @param pRect The paddle's Rectangle component
             * @param type The type of power-up
             */
            auto _applyPowerUp(engine::components::Rectangle &pRect, wall_breaker::components::PowerUpType type) -> void;
    };
}
