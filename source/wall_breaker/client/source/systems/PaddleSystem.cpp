/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** PaddleSystem
*/

#include "wall_breaker/systems/PaddleSystem.hpp"

namespace wall_breaker::systems
{
    PaddleSystem::PaddleSystem(const std::shared_ptr<graphic::library::IInput> &input) :
        _input(input)
    {
    }

    auto PaddleSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<wall_breaker::components::Paddle> &paddles, engine::ecs::SparseArray<engine::components::Position> &positions,
                                  engine::ecs::SparseArray<engine::components::Rectangle> &rects) -> void
    {
        for (auto &&[i, paddle, pos, rect] : engine::ecs::Zipper(paddles, positions, rects)) {
            if (this->_input->isKeyDown(engine::enums::Key::LEFT) || this->_input->isKeyDown(engine::enums::Key::Q)) {
                pos.setX(pos.getX() - static_cast<int16_t>(paddle.speed));
            }
            if (this->_input->isKeyDown(engine::enums::Key::RIGHT) || this->_input->isKeyDown(engine::enums::Key::D)) {
                pos.setX(pos.getX() + static_cast<int16_t>(paddle.speed));
            }

            if (pos.getX() < 0) {
                pos.setX(0);
            }
            if (pos.getX() > 1920 - rect.getWidth()) {
                pos.setX(1920 - rect.getWidth());
            }
        }
    }
}
