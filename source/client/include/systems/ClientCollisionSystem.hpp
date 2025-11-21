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
    /**
     * @brief System to handle client-side collision detection
     */
    class ClientCollisionSystem
    {
        public:
            /**
             * @brief Construct a new Client Collision System object
             */
            ClientCollisionSystem() = default;

            /**
             * @brief Destroy the Client Collision System object
             */
            ~ClientCollisionSystem() = default;

            /**
             * @brief Process collisions between controllable entities
             *
             * @param r The ECS registry
             * @param positions Sparse array of Position components
             * @param colliders Sparse array of Collider components
             * @param controllers Sparse array of Controllable components
             */
            auto operator()(ecs::Registry &r, ecs::SparseArray<components::Position> &positions, ecs::SparseArray<components::Collider> &colliders,
                            ecs::SparseArray<components::Controllable> &controllers) -> void;
    };
}
