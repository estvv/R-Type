/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** WaveSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "config/JsonObject.hpp"

#include "managers/EventManager.hpp"
#include "logic/ServerLogic.hpp"

#include "events/entity/EntitySpawnEvent.hpp"

#include "components/Scroll.hpp"
#include "components/Viewport.hpp"

namespace server::systems
{
    /**
     * @brief System to handle wave spawning logic
     */
    class WaveSystem
    {
        public:
            /**
             * @brief Construct a new Wave System object
             *
             * @param eventManager Shared pointer to the Event Manager
             * @param spawnsConfig Configuration for entity spawns
             */
            WaveSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager, const engine::config::JsonObject &spawnsConfig);

            /**
             * @brief Process the wave system
             *
             * @param registry The ECS registry
             */
            void operator()(engine::ecs::Registry &registry);

        private:
            /**
             * @brief Shared pointer to the Event Manager
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;

            /**
             * @brief Configuration for entity spawns
             */
            engine::config::JsonObject _spawnsConfig;

            /**
             * @brief Track spawned entities to prevent duplicate spawns
             */
            std::vector<bool> _spawned;
    };
}
