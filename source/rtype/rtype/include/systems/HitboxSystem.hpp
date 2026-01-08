/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** HitboxSystem
*/

#pragma once

#include <iostream>

#include "components/Hitbox.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"

#include "core/Engine.hpp"

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "events/Events.hpp"

namespace rtype::systems
{
    class HitboxSystem
    {
        public:
            /**
             * @brief Construct a new Hitbox System object
             */
            HitboxSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager);

            /**
             * @brief Destroy the Hitbox System object
             */
            ~HitboxSystem() = default;

            /**
             * @brief The main function of the Hitbox System
             *
             * @param registry The ECS registry
             * @param positions The Position components sparse array
             * @param hitboxes The Hitbox components sparse array
             * @param scales The Scale components sparse array
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Hitbox> &hitboxes,
                            engine::ecs::SparseArray<engine::components::Scale> &scales) -> void;

        private:
            /**
             * @brief The event manager instance
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;

            auto _isColliding(const engine::components::Position &posA, const rtype::components::Hitbox &hitboxA, const engine::components::Rectangle &rectA, float scaleA,
                              const engine::components::Position &posB, const rtype::components::Hitbox &hitboxB, const engine::components::Rectangle &rectB, float scaleB) -> bool;
    };
}
