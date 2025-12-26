/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MovementSystem
*/

#include "systems/MovementSystem.hpp"

namespace rtype::systems
{
    auto MovementSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<rtype::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Velocity> &velocities,
                                    engine::ecs::SparseArray<rtype::components::Type> &types) -> void
    {
        for (auto &&[i, pos, vel] : engine::ecs::Zipper(positions, velocities)) {
            float dx = vel.getVx();
            float dy = vel.getVy();

            vel.setDx(dx);
            vel.setDy(dy);

            pos.setX(pos.getX() + static_cast<uint16_t>(dx));
            pos.setY(pos.getY() + static_cast<uint16_t>(dy));
        }

        for (auto &&[_, vel, type] : engine::ecs::Zipper(velocities, types)) {
            if (type.getType() == static_cast<int>(rtype::enums::EntityType::PLAYER)) {
                vel.setVx(0);
                vel.setVy(0);
            }
        }
    }
}
