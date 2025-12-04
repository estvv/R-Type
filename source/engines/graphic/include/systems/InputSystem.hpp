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
#include "graphic/library/IInput.hpp"

namespace graphic::systems
{
    /**
     * @brief System to handle input and update entity velocities
     */
    class InputSystem
    {
        public:
            using Registry = engine::ecs::Registry;
            template <typename T>
            using SparseArray  = engine::ecs::SparseArray<T>;
            using Controllable = rtype::components::Controllable;
            using Velocity     = rtype::components::Velocity;

            /**
             * @brief Construct a new Input System object
             *
             * @param input Shared pointer to the IInput interface
             */
            InputSystem(std::shared_ptr<graphic::library::IInput> input);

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
            auto operator()(Registry &r, SparseArray<Controllable> &ctrls, SparseArray<Velocity> &vels) -> void;

        private:
            /**
             * @brief Shared pointer to the IInput interface
             */
            std::shared_ptr<graphic::library::IInput> _input;
    };
}
