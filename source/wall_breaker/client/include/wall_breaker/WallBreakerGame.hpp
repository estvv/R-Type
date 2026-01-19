/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** WallBreakerGame
*/

#pragma once

#include <cstdlib>
#include <ctime>
#include <memory>

#include "core/GameEngine.hpp"
#include "raylib/RaylibWrapper.hpp"

#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Velocity.hpp"
#include "wall_breaker/components/Ball.hpp"
#include "wall_breaker/components/Brick.hpp"
#include "wall_breaker/components/Paddle.hpp"
#include "wall_breaker/components/PowerUp.hpp"

#include "wall_breaker/systems/BallSystem.hpp"
#include "wall_breaker/systems/PaddleSystem.hpp"
#include "wall_breaker/systems/PowerUpSystem.hpp"
#include "wall_breaker/systems/StageSystem.hpp"

#include "systems/ClearScreenSystem.hpp"
#include "systems/DrawingEndSystem.hpp"
#include "systems/DrawingStartSystem.hpp"
#include "systems/RectRenderingSystem.hpp"

namespace wall_breaker
{
    class WallBreakerGame
    {
        public:
            /**
             * @brief Construct a new Wall Breaker Game object
             */
            WallBreakerGame();

            /**
             * @brief Destroy the Wall Breaker Game object
             */
            ~WallBreakerGame() = default;

            /**
             * @brief Initialize the Wall Breaker game
             */
            auto init(void) -> void;

            /**
             * @brief Run the Wall Breaker game loop
             */
            auto run(void) -> void;

        private:
            /**
             * @brief Setup the game entities
             */
            std::shared_ptr<game::core::GameEngine> _gameEngine;

            /**
             * @brief Raylib wrapper for rendering
             */
            std::shared_ptr<graphic::raylib::RaylibWrapper> _wrapper;

            /**
             * @brief Game running state
             */
            bool _isRunning;
    };
}
