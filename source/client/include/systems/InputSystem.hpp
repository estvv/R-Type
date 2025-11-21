/*
** EPITECH PROJECT, 2025
** r-type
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
    class InputSystem
    {
        public:
            InputSystem(std::shared_ptr<renderer::IInput> input);
            ~InputSystem() = default;

            void operator()(ecs::Registry &r, ecs::SparseArray<components::Controllable> &ctrls, ecs::SparseArray<components::Velocity> &vels);

        private:
            std::shared_ptr<renderer::IInput> _input;
    };
}
