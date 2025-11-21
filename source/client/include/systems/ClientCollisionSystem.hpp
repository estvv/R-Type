/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ClientCollisionSystem
*/

#pragma once

#include "components/Collider.hpp"
#include "components/Controllable.hpp"
#include "components/Position.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "maths/CollisionUtils.hpp"

namespace systems
{
    class ClientCollisionSystem
    {
        public:
            ClientCollisionSystem() = default;

            ~ClientCollisionSystem() = default;

            auto operator()(ecs::Registry &r, ecs::SparseArray<components::Position> &positions, ecs::SparseArray<components::Collider> &colliders,
                            ecs::SparseArray<components::Controllable> &controllers) -> void;
    };
}
