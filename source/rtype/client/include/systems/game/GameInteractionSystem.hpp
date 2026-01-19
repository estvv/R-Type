/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** GameInteractionSystem
*/

#pragma once

#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"

#include "library/IInput.hpp"

#include "events/Events.hpp"
#include "managers/EventManager.hpp"

#include "components/Controllable.hpp"
#include "components/NetworkID.hpp"

#include "Timer.hpp"

namespace client::systems
{
    /**
     * @brief System to handle input and update entity velocities
     */
    class GameInteractionSystem
    {
        public:
            /**
             * @brief Construct a new Game Interaction System object
             *
             * @param input Shared pointer to the IInput interface
             * @param eventManager Shared pointer to the Event Manager manager
             */
            GameInteractionSystem(const std::shared_ptr<graphic::library::IInput> &input, const std::shared_ptr<engine::managers::EventManager> &eventManager);

            /**
             * @brief Destroy the Game Interaction System object
             */
            ~GameInteractionSystem() = default;

            /**
             * @brief Bind a key to an action
             *
             * @param key The key to bind
             * @param action The action ID to trigger
             * @param triggerOnPress If true, the action is triggered on key press, otherwise on key down
             */
            auto bindKey(engine::enums::Key key, uint8_t action, bool triggerOnPress = false) -> void;

            /**
             * @brief Bind an action ID to a callback
             *
             * @param action The action ID
             * @param callback The callback to execute
             */
            auto bindAction(unsigned int action, std::function<void()> callback) -> void;

            /**
             * @brief Process input and update velocities of controllable entities
             *
             * @param r The ECS registry
             * @param ctrls Sparse array of Controllable components
             * @param netIds Sparse array of NetworkID components
             */
            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<rtype::components::Controllable> &ctrls, engine::ecs::SparseArray<game::components::NetworkID> &netIds) -> void;

        private:
            /**
             * @brief Shared pointer to the IInput interface
             */
            std::shared_ptr<graphic::library::IInput> _input;

            /**
             * @brief Shared pointer to the Event Manager manager
             */
            std::shared_ptr<engine::managers::EventManager> _eventManager;

            /**
             * @brief Map of keybinds (KEY_Z -> "move_up")
             */
            std::unordered_map<engine::enums::Key, std::pair<uint8_t, bool>> _keybinds;

            /**
             * @brief Map of action ("move_up" -> function)
             */
            std::unordered_map<unsigned int, std::function<void()>> _callbacks;

            /**
             * @brief The sequence ID counter for actions
             */
            uint32_t _sequenceId = 0;

            /**
             * @brief Timer to calculate delta time
             */
            engine::Timer _timer;
    };
}
