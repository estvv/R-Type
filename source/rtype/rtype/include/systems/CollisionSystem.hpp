/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionSystem
*/

#pragma once

#include <iostream>

#include "components/Collider.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Scale.hpp"

#include "core/Engine.hpp"

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "events/Events.hpp"

namespace rtype::systems
{
    class CollisionSystem
    {
        public:
            /**
             * @brief Construct a new Collision System object
             */
            CollisionSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager);

            /**
             * @brief Destroy the Collision System object
             */
            ~CollisionSystem() = default;

            /**
             * @brief The function call operator for the Collision System
             *
             * @param r The ECS registry
             * @param pos The sparse array of Position components
             * @param col The sparse array of Collider components
             * @param netIds The sparse array of NetworkID components
             * @param scales The sparse array of Scale components
             */
            auto operator()(engine::ecs::Registry &, engine::ecs::SparseArray<engine::components::Position> &pos, engine::ecs::SparseArray<rtype::components::Collider> &col,
                            engine::ecs::SparseArray<game::components::NetworkID> &netIds, engine::ecs::SparseArray<engine::components::Scale> &scales) -> void;

        private:
            /**
             * @brief The event manager instance
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;

            /**
             * @brief
             *
             * @param posA
             * @param colA
             * @param posB
             * @param colB
             * @return true
             * @return false
             */
            auto _isColliding(const engine::components::Position &posA, const rtype::components::Collider &colA, float scaleA, const engine::components::Position &posB,
                              const rtype::components::Collider &colB, float scaleB) -> bool;
    };
}
