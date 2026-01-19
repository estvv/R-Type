/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** PongGame
*/

#pragma once

#include "core/GameEngine.hpp"
#include "raylib/RaylibWrapper.hpp"
#include <memory>

namespace pong
{
    class PongGame {
        public:
            PongGame();
            ~PongGame() = default;

            void init();
            void run();

        private:
            std::shared_ptr<game::core::GameEngine> _gameEngine;
            std::shared_ptr<graphic::raylib::RaylibWrapper> _wrapper;
            bool _isRunning;
    };
}
