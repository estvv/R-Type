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
            float dx = vel.getVx();
            float dy = vel.getVy();

            vel.setDx(dx);
            vel.setDy(dy);

            pos.setX(pos.getX() + dx);
            pos.setY(pos.getY() + dy);

            if (ctl[i]) {
                vel.setVx(0.F);
                vel.setVy(0.F);
            }
        }
    }
}
