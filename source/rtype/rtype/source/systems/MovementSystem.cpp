/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MovementSystem
*/

#include "systems/MovementSystem.hpp"

namespace rtype::systems
{
    auto MovementSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<rtype::components::Position> &positions,
                                    engine::ecs::SparseArray<rtype::components::Velocity> &velocities) -> void
    {
        for (auto &&[i, pos, vel] : engine::ecs::Zipper(positions, velocities)) {
            pos.setX(pos.getX() + vel.getVx());
            pos.setY(pos.getY() + vel.getVy());
        }
    }
}
