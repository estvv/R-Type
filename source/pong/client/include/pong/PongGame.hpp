/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** PongGame
*/

#pragma once

#include <memory>

#include "core/GameEngine.hpp"
#include "raylib/RaylibWrapper.hpp"

#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Velocity.hpp"
#include "pong/components/Ball.hpp"
#include "pong/components/Paddle.hpp"

#include "pong/systems/BallSystem.hpp"
#include "pong/systems/PaddleSystem.hpp"

#include "systems/ClearScreenSystem.hpp"
#include "systems/DrawingEndSystem.hpp"
#include "systems/DrawingStartSystem.hpp"
#include "systems/RectRenderingSystem.hpp"

namespace pong
{
    class PongGame
    {
        public:
            /**
             * @brief Construct a new Pong Game object
             */
            PongGame();

            /**
             * @brief Destroy the Pong Game object
             */
            ~PongGame() = default;

            /**
             * @brief Initialize the Pong game
             */
            auto init(void) -> void;

            /**
             * @brief Run the Pong game loop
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
             * @brief Flag to indicate if the game is running
             */
            bool _isRunning;
    };
}
