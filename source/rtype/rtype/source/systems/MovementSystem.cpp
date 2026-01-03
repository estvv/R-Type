/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MovementSystem
*/

#include "systems/MovementSystem.hpp"

namespace rtype::systems
{
    auto MovementSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities,
                                    engine::ecs::SparseArray<rtype::components::Type> &types) -> void
    {
        for (auto &&[i, pos, vel] : engine::ecs::Zipper(positions, velocities)) {
            int8_t vx = vel.getVx();
            int8_t vy = vel.getVy();

            pos.setX(pos.getX() + static_cast<uint16_t>(vx));
            pos.setY(pos.getY() + static_cast<uint16_t>(vy));
        }

        for (auto &&[_, vel, type] : engine::ecs::Zipper(velocities, types)) {
            if (type.getType() == static_cast<uint8_t>(rtype::enums::EntityType::PLAYER)) {
                vel.setVx(0);
                vel.setVy(0);
            }
        }
    }
}
