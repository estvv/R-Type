/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MovementSystem
*/

#include "systems/MovementSystem.hpp"
#include <iostream>

namespace rtype::systems
{
    auto MovementSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &pos, engine::ecs::SparseArray<game::components::Velocity> &vel) -> void
    {
        for (auto &&[_, pos, vel] : engine::ecs::Zipper(pos, vel)) {
            pos.setX(pos.getX() + static_cast<int8_t>(vel.getVx()));
            pos.setY(pos.getY() + static_cast<int8_t>(vel.getVy()));
        }
    }
}
