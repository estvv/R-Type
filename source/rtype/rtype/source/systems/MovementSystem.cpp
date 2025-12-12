/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MovementSystem
*/

#include "systems/MovementSystem.hpp"

namespace rtype::systems
{
    auto MovementSystem::operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<rtype::components::Position> &positions,
                                    engine::ecs::SparseArray<rtype::components::Velocity> &velocities) -> void
    {
        auto &ctl = registry.getComponents<rtype::components::Controllable>();

        for (auto &&[i, pos, vel] : engine::ecs::Zipper(positions, velocities)) {
            pos.setX(pos.getX() + vel.getVx());
            pos.setY(pos.getY() + vel.getVy());

            if (ctl[i]) {
                vel.setVx(0.0F);
                vel.setVy(0.0F);
            }
        }
    }
}
