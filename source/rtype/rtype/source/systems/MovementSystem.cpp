/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MovementSystem
*/

#include "systems/MovementSystem.hpp"

namespace rtype::systems
{
    auto MovementSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &pos, engine::ecs::SparseArray<game::components::Velocity> &vel) -> void
    {
        float dt = static_cast<float>(this->_timer.getSeconds());

        this->_timer.restart();
        for (auto &&[_, pos, vel] : engine::ecs::Zipper(pos, vel)) {
            pos.setX(pos.getX() + (vel.getVx() * dt));
            pos.setY(pos.getY() + (vel.getVy() * dt));
        }
    }
}
