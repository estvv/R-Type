/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** ClientPredictionSystem
*/

#pragma once

#include "core/GameEngine.hpp"
#include "ecs/Registry.hpp"
#include "events/Events.hpp"
#include "managers/EventManager.hpp"

#include "components/Controllable.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"

#include "logic/RTypeLogic.hpp"

#include <deque>

namespace client::systems
{
    /**
     * @brief Structure to store input state for prediction
     */
    struct InputState
    {
        public:
            uint32_t sequenceId;
            rtype::enums::GameAction action;
            float dt;
    };

    /**
     * @brief System to handle client-side prediction and server reconciliation
     */
    class ClientPredictionSystem
    {
        public:
            /**
             * @brief The factor used for smooth linear interpolation of position corrections
             */
            static constexpr float SMOOTH_FACTOR = 0.5F;

            /**
             * @brief The squared distance threshold above which the client will snap to the server position instead of interpolating
             */
            static constexpr float SNAP_THRESHOLD_SQ = 2500.0F;

            /**
             * @brief Construct a new Client Prediction System object
             *
             * @param eventManager The event manager
             */
            ClientPredictionSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager);

            /**
             * @brief Destroy the Client Prediction System object
             */
            ~ClientPredictionSystem() = default;

            /**
             * @brief Run the system
             *
             * @param registry The ECS registry
             * @param positions Sparse array of Position components
             * @param velocities Sparse array of Velocity components
             * @param netIds Sparse array of NetworkID components
             * @param controllables Sparse array of Controllable components
             */
            auto operator()(engine::ecs::Registry &registry, engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<game::components::Velocity> &velocities,
                            engine::ecs::SparseArray<game::components::NetworkID> &netIds, engine::ecs::SparseArray<rtype::components::Controllable> &controllables) -> void;

            /**
             * @brief Handle server position update and perform reconciliation
             *
             * @param event The position update event
             * @param engine The game engine
             */
            auto onEntityUpdatePosition(const rtype::events::EntityUpdatePositionEvent &event, const std::shared_ptr<game::core::GameEngine> &engine) -> void;

            /**
             * @brief Handle local game action and store it for prediction
             *
             * @param event The game action event
             */
            auto onGameClientAction(const rtype::events::GameClientActionEvent &event) -> void;

            /**
             * @brief Add an input to the pending queue
             *
             * @param sequenceId The sequence ID of the input
             * @param action The action performed
             * @param dt The delta time of the frame
             */
            auto addInput(uint32_t sequenceId, rtype::enums::GameAction action, float dt) -> void;

            /**
             * @brief Reset the prediction system state
             */
            auto resetState(void) -> void;

        private:
            /**
             * @brief Event manager for publishing and subscribing to events
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;

            /**
             * @brief Queue of pending inputs for client-side prediction
             */
            std::deque<InputState> _pendingInputs;
    };
}
