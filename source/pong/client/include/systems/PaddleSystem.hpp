/*
** EPITECH PROJECT, 2026
** Pong
** File description:
** PaddleSystem
*/

#pragma once

#include "components/Paddle.hpp"
#include "components/Position.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "library/IInput.hpp"
#include "enums/Key.hpp"

namespace pong::systems
{
    class PaddleSystem
    {
        public:
            PaddleSystem(const std::shared_ptr<graphic::library::IInput> &input) : _input(input) {}

            void operator()(engine::ecs::Registry &,
                            engine::ecs::SparseArray<pong::components::Paddle> &paddles,
                            engine::ecs::SparseArray<engine::components::Position> &positions)
            {
                for (auto &&[i, paddle, pos] : engine::ecs::Zipper(paddles, positions)) {
                    if (paddle.id == pong::components::PlayerID::PLAYER_1) {
                        if (_input->isKeyDown(engine::enums::Key::Z)) {
                            pos.setY(pos.getY() - paddle.speed);
                        }
                        if (_input->isKeyDown(engine::enums::Key::S)) {
                            pos.setY(pos.getY() + paddle.speed);
                        }
                    } else if (paddle.id == pong::components::PlayerID::PLAYER_2) {
                        if (_input->isKeyDown(engine::enums::Key::UP)) {
                            pos.setY(pos.getY() - paddle.speed);
                        }
                        if (_input->isKeyDown(engine::enums::Key::DOWN)) {
                            pos.setY(pos.getY() + paddle.speed);
                        }
                    }
                    
                    // Simple bounds checking
                    if (pos.getY() < 0) pos.setY(0);
                    if (pos.getY() > 1080 - 100) pos.setY(1080 - 100);
                }
            }

        private:
            std::shared_ptr<graphic::library::IInput> _input;
    };
}
