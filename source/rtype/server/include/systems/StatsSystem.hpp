/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** StatsSystem
*/

#pragma once

#include <map>
#include <memory>
#include "components/Hitbox.hpp"
#include "components/NetworkID.hpp"
#include "components/PlayerStats.hpp"
#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "events/BulletFiredEvent.hpp"
#include "events/Events.hpp"
#include "logger/Logger.hpp"
#include "managers/EventManager.hpp"

namespace server::systems
{
    /**
     * @brief System to track player statistics based on game events
     */
    class StatsSystem
    {
        public:
            /**
             * @brief Construct a new Stats System object
             *
             * @param eventManager The event manager to subscribe to/publish events
             */
            StatsSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager);

            /**
             * @brief Operator to make it a compatible system (even if unused for iteration)
             *
             * @param registry The ECS registry
             * @param stats The sparse array of player stats
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<rtype::components::PlayerStats> &stats) -> void;

            /**
             * @brief Handle Bullet Fired Event
             *
             * @param event The bullet fired event
             */
            auto onBulletFired(const server::events::BulletFiredEvent &event) -> void;

            /**
             * @brief Handle Entity Collision Event
             *
             * @param registry The ECS registry
             * @param event The entity collision event
             */
            auto onEntityCollision(engine::ecs::Registry &registry, const rtype::events::EntityCollisionEvent &event) -> void;

        private:
            /**
             * @brief The event manager
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;

            /**
             * @brief Map linking bullet Network IDs to owner Network IDs
             */
            std::map<uint32_t, uint32_t> _bulletToPlayer;
    };
}
