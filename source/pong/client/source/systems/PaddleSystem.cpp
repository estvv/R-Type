/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** PaddleSystem
*/

#include "pong/systems/PaddleSystem.hpp"

namespace pong::systems
{
    PaddleSystem::PaddleSystem(const std::shared_ptr<graphic::library::IInput> &input) :
        _input(input)
    {
    }

    auto PaddleSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<pong::components::Paddle> &paddles, engine::ecs::SparseArray<engine::components::Position> &positions) -> void
    {
        for (auto &&[i, paddle, pos] : engine::ecs::Zipper(paddles, positions)) {
            if (paddle.id == pong::components::PlayerID::PLAYER_1) {
                if (this->_input->isKeyDown(engine::enums::Key::W)) {
                    pos.setY(pos.getY() - paddle.speed);
                }
                if (this->_input->isKeyDown(engine::enums::Key::S)) {
                    pos.setY(pos.getY() + paddle.speed);
                }
            } else if (paddle.id == pong::components::PlayerID::PLAYER_2) {
                if (this->_input->isKeyDown(engine::enums::Key::UP)) {
                    pos.setY(pos.getY() - paddle.speed);
                }
                if (this->_input->isKeyDown(engine::enums::Key::DOWN)) {
                    pos.setY(pos.getY() + paddle.speed);
                }
            }

            if (pos.getY() < 0) {
                pos.setY(0);
            }
            if (pos.getY() > 1080 - 100) {
                pos.setY(1080 - 100);
            }
        }
    }
}
