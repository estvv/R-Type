/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InputSystem
*/

#pragma once

#include "components/Controllable.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "library/IInput.hpp"
#include "managers/EventManager.hpp"

namespace graphic::systems
{
    /**
     * @brief System to handle input and update entity velocities
     */
    class InputSystem
    {
        public:
            using Registry = engine::ecs::Registry;
            using Controllable = rtype::components::Controllable;

            /**
             * @brief Construct a new Input System object
             *
             * @param input Shared pointer to the IInput interface
             */
            InputSystem(std::shared_ptr<graphic::library::IInput> input, std::shared_ptr<engine::managers::EventManager> eventManager);

            /**
             * @brief Destroy the Input System object
             */
            ~InputSystem() = default;

            /**
             * @brief Bind a key to an action name
             */
            auto bindKey(engine::enums::Key key, std::string action) -> void;

            /**
             * @brief Bind an action name to a callback
             */
            auto bindAction(const std::string &action, std::function<void()> callback) -> void;

            /**
             * @brief Process input and update velocities of controllable entities
             *
             * @param r The ECS registry
             * @param ctrls Sparse array of Controllable components
             * @param vels Sparse array of Velocity components
             */
            auto operator()([[maybe_unused]] Registry &r, engine::ecs::SparseArray<Controllable> &ctrls) -> void;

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
            std::unordered_map<engine::enums::Key, std::string> _keybinds;

            /**
             * @brief Map of action ("move_up" -> function)
             */
            std::unordered_map<std::string, std::function<void()>> _callbacks;
    };
}
