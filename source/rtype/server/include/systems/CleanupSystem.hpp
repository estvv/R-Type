/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** CleanupSystem
*/

#pragma once

#include "components/Controllable.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Scroll.hpp"
#include "components/Viewport.hpp"
#include "components/Hitbox.hpp"

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "events/entity/EntityKillEvent.hpp"
#include "managers/EventManager.hpp"

namespace server::systems
{
    /**
     * @brief System to cleanup out-of-bounds entities
     */
    class CleanupSystem
    {
        public:
            /**
             * @brief Construct a new Cleanup System object
             *
             * @param eventManager The event manager
             */
            CleanupSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager);

            /**
             * @brief Cleanup entities that are out of bounds
             *
             * @param r The ECS registry
             * @param positions The positions sparse array
             */
            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<engine::components::Position> &positions) -> void;

        private:
            /**
             * @brief The event manager
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;
    };
}
