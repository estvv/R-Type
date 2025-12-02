/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ClientMovementSystem
*/

#pragma once

#include "components/Position.hpp"
#include "components/Velocity.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

namespace client::systems
{
    class ClientMovementSystem
    {
        public:
            ClientMovementSystem()  = default;
            ~ClientMovementSystem() = default;

            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<game::components::Position> &pos, engine::ecs::SparseArray<game::components::Velocity> &vel) -> void;
    };
}
