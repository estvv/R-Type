/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** MovementSystem
*/

#include "systems/MovementSystem.hpp"

namespace game::systems
{
    auto MovementSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<game::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities) -> void
    {
        for (auto &&[i, pos, vel] : engine::ecs::Zipper(positions, velocities)) {
            pos.setX(pos.getX() + vel.getVx());
            pos.setY(pos.getY() + vel.getVy());
        }
    }
}
