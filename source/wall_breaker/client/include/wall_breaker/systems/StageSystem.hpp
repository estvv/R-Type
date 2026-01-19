/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** StageSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "core/GameEngine.hpp"

#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Velocity.hpp"
#include "wall_breaker/components/Ball.hpp"
#include "wall_breaker/components/Brick.hpp"

namespace wall_breaker::systems
{
    class StageSystem
    {
        public:
            /**
             * @brief Construct a new Stage System object
             *
             * @param engine Shared pointer to the game engine
             */
            StageSystem(const std::shared_ptr<game::core::GameEngine> &engine);

            /**
             * @brief Destroy the Stage System object
             */
            ~StageSystem() = default;

            /**
             * @brief Update the stage based on brick components
             *
             * @param registry The ECS registry
             * @param bricks Sparse array of Brick components
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<wall_breaker::components::Brick> &bricks) -> void;

        private:
            /**
             * @brief Load a specific stage into the game
             *
             * @param registry The ECS registry
             * @param stage The stage number to load
             */
            auto _loadStage(engine::ecs::Registry &registry, int stage) -> void;

            /**
             * @brief Shared pointer to the game engine
             */
            std::shared_ptr<game::core::GameEngine> _engine;

            /**
             * @brief Current stage number
             */
            int _currentStage;

            /**
             * @brief Flag indicating if a stage transition is in progress
             */
            bool _isStageTransition;
    };
}
