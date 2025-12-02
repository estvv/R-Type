/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ClientMovementSystem
*/

#include "systems/ClientMovementSystem.hpp"

namespace client::systems
{
    void ClientMovementSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<game::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities)
    {
        for (auto &&[i, pos, vel] : engine::ecs::Zipper(positions, velocities)) {
            pos.setX(pos.getX() + vel.getVx());
            pos.setY(pos.getY() + vel.getVy());
        }
    }
}
