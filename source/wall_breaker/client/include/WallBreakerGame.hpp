/*
** EPITECH PROJECT, 2026
** Wall Breaker
** File description:
** WallBreakerGame
*/

#pragma once

#include "core/GameEngine.hpp"
#include "raylib/RaylibWrapper.hpp"
#include <memory>

namespace wall_breaker
{
    class WallBreakerGame {
        public:
            WallBreakerGame();
            ~WallBreakerGame() = default;

            void init();
            void run();

        private:
            std::shared_ptr<game::core::GameEngine> _gameEngine;
            std::shared_ptr<graphic::raylib::RaylibWrapper> _wrapper;
            bool _isRunning;
    };
}
