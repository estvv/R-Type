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
        for (auto &&[i, pos, vel] : engine::ecs::Zipper(pos, vel)) {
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
    }
}
