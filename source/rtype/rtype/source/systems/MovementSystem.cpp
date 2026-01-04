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
    auto MovementSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities,
                                    engine::ecs::SparseArray<rtype::components::Type> &types) -> void
    {
        for (auto &&[i, pos, vel] : engine::ecs::Zipper(positions, velocities)) {
            int16_t vx = vel.getVx();
            int16_t vy = vel.getVy();

            if (vx == 0 && vy == 0) {
                continue;
            }

            int32_t nextX = static_cast<int32_t>(pos.getX()) + vx;
            int32_t nextY = static_cast<int32_t>(pos.getY()) + vy;

            pos.setX(static_cast<uint16_t>(nextX));
            pos.setY(static_cast<uint16_t>(nextY));
        }

        for (auto &&[_, vel, type] : engine::ecs::Zipper(velocities, types)) {
            if (type.getType() == static_cast<uint8_t>(rtype::enums::EntityType::PLAYER)) {
                vel.setVx(0);
                vel.setVy(0);
            }
        }
    }
}
