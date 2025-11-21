/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** MovementSystem
*/

#include "systems/MovementSystem.hpp"

namespace systems
{
    void MovementSystem::operator()(ecs::Registry &r, ecs::SparseArray<components::Position> &positions, ecs::SparseArray<components::Velocity> &velocities)
    {
        for (auto [i, pos, vel] : ecs::Zipper(positions, velocities)) {
            float newX = pos.getX() + vel.getVx(); // * static_cast<float>(dt);
            float newY = pos.getY() + vel.getVy(); // * static_cast<float>(dt);

            pos.setX(newX);
            pos.setY(newY);
        }
    }
}
