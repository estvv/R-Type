/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InputSystem
*/

#pragma once

#include <cmath>
#include <memory>
#include "components/Controllable.hpp"
#include "components/Velocity.hpp"
#include "ecs/Registry.hpp"
#include "ecs/Zipper.hpp"
#include "interfaces/renderer/IInput.hpp"

namespace systems
{
    /**
     * @brief System to handle input and update entity velocities
     */
    class InputSystem
    {
        public:
            /**
             * @brief Construct a new Input System object
             *
             * @param input Shared pointer to the IInput interface
             */
            InputSystem(std::shared_ptr<renderer::IInput> input);

            /**
             * @brief Destroy the Input System object
             */
            ~InputSystem() = default;

            /**
             * @brief Process input and update velocities of controllable entities
             *
             * @param r The ECS registry
             * @param ctrls Sparse array of Controllable components
             * @param vels Sparse array of Velocity components
             */
            void operator()(ecs::Registry &r, ecs::SparseArray<components::Controllable> &ctrls, ecs::SparseArray<components::Velocity> &vels);

        private:
            /**
             * @brief Shared pointer to the IInput interface
             */
            std::shared_ptr<renderer::IInput> _input;
    };
}
