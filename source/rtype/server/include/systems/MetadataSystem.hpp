/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** MetadataSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"
#include "managers/EventManager.hpp"

#include "components/Controllable.hpp"
#include "components/Life.hpp"
#include "components/NetworkID.hpp"
#include "components/Text.hpp"

#include "events/game/GameUpdateMetadataEvent.hpp"

#include "logger/Logger.hpp"
#include "network/handlers/ServerHandler.hpp"

namespace server::systems
{
    class MetadataSystem
    {
        public:
            /**
             * @brief Construct a new Metadata System object
             *
             * @param eventManager Shared pointer to the EventManager
             * @param serverHandler Shared pointer to the ServerHandler
             */
            MetadataSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager, const std::shared_ptr<game::network::handlers::ServerHandler> &serverHandler);

            /**
             * @brief Destroy the Metadata System object
             */
            ~MetadataSystem() = default;

            /**
             * @brief Process controllable entities to update metadata
             *
             * @param registry The ECS registry
             * @param networkIds Sparse array of NetworkID components
             * @param texts Sparse array of Text components
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<game::components::NetworkID> &networkIds, engine::ecs::SparseArray<engine::components::Text> &texts) -> void;

        private:
            /**
             * @brief Shared pointer to the EventManager
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;

            /**
             * @brief Shared pointer to the ServerHandler
             */
            std::shared_ptr<game::network::handlers::ServerHandler> _serverHandler;

            /**
             * @brief Tick counter to control update frequency
             */
            uint32_t _tickCount;
    };
}
