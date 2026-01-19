/*
** EPITECH PROJECT, 2026
** Wall Breaker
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

namespace wall_breaker::systems
{
    class PaddleSystem
    {
        public:
            PaddleSystem(const std::shared_ptr<graphic::library::IInput> &input) : _input(input) {}

            void operator()(engine::ecs::Registry &,
                            engine::ecs::SparseArray<wall_breaker::components::Paddle> &paddles,
                            engine::ecs::SparseArray<engine::components::Position> &positions)
            {
                for (auto &&[i, paddle, pos] : engine::ecs::Zipper(paddles, positions)) {
                    if (_input->isKeyDown(engine::enums::Key::LEFT) || _input->isKeyDown(engine::enums::Key::Q)) {
                        pos.setX(pos.getX() - static_cast<int16_t>(paddle.speed));
                    }
                    if (_input->isKeyDown(engine::enums::Key::RIGHT) || _input->isKeyDown(engine::enums::Key::D)) {
                        pos.setX(pos.getX() + static_cast<int16_t>(paddle.speed));
                    }

                    // Bounds
                    if (pos.getX() < 0) pos.setX(0);
                    if (pos.getX() > 1920 - 150) pos.setX(1920 - 150);
                }
            }

        private:
            std::shared_ptr<graphic::library::IInput> _input;
    };
}
