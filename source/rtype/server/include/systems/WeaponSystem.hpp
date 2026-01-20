/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** WeaponSystem
*/

#pragma once

#include "Timer.hpp"
#include "components/Hitbox.hpp"
#include "components/NetworkID.hpp"
#include "components/PlayerStats.hpp"
#include "components/Position.hpp"
#include "components/Rate.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Weapon.hpp"

#include "events/BulletFiredEvent.hpp"

#include "logic/ServerLogic.hpp"
#include "managers/EventManager.hpp"

namespace server::systems
{
    /**
     * @brief System to handle weapon firing and projectile spawning
     */
    class WeaponSystem
    {
        public:
            /**
             * @brief Construct a new Weapon System object
             *
             * @param eventManager The event manager to publish spawn events
             */
            WeaponSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager);

            /**
             * @brief Process the weapon firing logic
             *
             * @param registry The ECS registry
             * @param positions The sparse array of Position components
             * @param weapons The sparse array of Weapon components
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<rtype::components::Weapon> &weapons) -> void;

        private:
            /**
             * @brief Timer to track elapsed time between updates
             */
            engine::Timer _timer;

            /**
             * @brief Event manager to publish events
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;
    };
}
