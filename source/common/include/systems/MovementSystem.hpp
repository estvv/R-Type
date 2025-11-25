/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** MovementSystem
*/

#pragma once

#include "components/Position.hpp"
#include "components/Velocity.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

namespace systems
{
    class MovementSystem
    {
        public:
            MovementSystem() = default;

            ~MovementSystem() = default;

            void operator()(ecs::Registry &r, ecs::SparseArray<components::Position> &positions, ecs::SparseArray<components::Velocity> &velocities);
    };
}
