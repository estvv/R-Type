/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerReconciliationSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "events/Events.hpp"
#include "managers/EventManager.hpp"

#include "components/Controllable.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"

#include <unordered_map>

namespace server::systems
{
    /**
     * @brief System to handle server-side reconciliation by syncing input ACKs with state
     */
    class ServerReconciliationSystem
    {
        public:
            /**
             * @brief Construct a new Server Reconciliation System object
             *
             * @param eventManager The event manager
             */
            ServerReconciliationSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager);

            /**
             * @brief Destroy the Server Reconciliation System object
             */
            ~ServerReconciliationSystem() = default;

            /**
             * @brief Run the system
             *
             * @param registry The ECS registry
             * @param netIds Sparse array of NetworkID components
             * @param positions Sparse array of Position components
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<game::components::NetworkID> &netIds, engine::ecs::SparseArray<engine::components::Position> &positions) -> void;

            /**
             * @brief Handle client action and track its sequence ID
             *
             * @param event The game client action event
             */
            auto onGameClientAction(const rtype::events::GameClientActionEvent &event) -> void;

        private:
            /**
             * @brief The event manager
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;
            
            /**
             * @brief Map of pending sequence IDs per network ID
             */
            std::unordered_map<uint32_t, uint32_t> _pendingSequenceIds;
            
            /**
             * @brief Map of committed sequence IDs per network ID
             */
            std::unordered_map<uint32_t, uint32_t> _committedSequenceIds;
            
            /**
             * @brief Map to track dirty state per network ID
             */
            std::unordered_map<uint32_t, bool> _dirty;
    };
}
