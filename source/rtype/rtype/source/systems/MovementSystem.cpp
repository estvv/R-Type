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
            float dx = vel.getVx();
            float dy = vel.getVy();

            vel.setDx(dx);
            vel.setDy(dy);

            pos.setX(pos.getX() + dx);
            pos.setY(pos.getY() + dy);

            vel.setVx(0.F);
            vel.setVy(0.F);
        }
    }
}
