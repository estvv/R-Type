/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** TextInputSystem.hpp
*/

#pragma once

#include <memory>

#include "ecs/Registry.hpp"
#include "ecs/SparseArray.hpp"
#include "ecs/Zipper.hpp"

#include "library/IInput.hpp"

#include "components/Focusable.hpp"
#include "components/Hoverable.hpp"
#include "components/MenuID.hpp"
#include "components/Position.hpp"
#include "components/Rectangle.hpp"
#include "components/Text.hpp"
#include "components/TextInput.hpp"

#include "utils/Keybinds.hpp"
#include "utils/Keyboard.hpp"

namespace graphic::systems
{
    class TextInputSystem
    {
        public:
            /**
             * @brief Construct a new Text Input System object
             *
             * @param input Shared pointer to the input interface
             */
            TextInputSystem(const std::shared_ptr<graphic::library::IInput> &input, bool isAzerty);

            /**
             * @brief Destroy the Text Input System object
             */
            ~TextInputSystem() = default;

            /**
             * @brief Process typing and focus for text input entities
             *
             * @param r The ECS registry
             * @param inputs Sparse array of TextInput components
             * @param texts Sparse array of Text components
             * @param positions Sparse array of Position components
             * @param rectangles Sparse array of Rectangle components
             * @param hovers Sparse array of Hoverable components
             * @param focus Sparse array of Focusable components
             * @param menuIds Sparse array of MenuID components
             */
            auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<graphic::components::TextInput> &inputs, engine::ecs::SparseArray<engine::components::Text> &texts,
                            engine::ecs::SparseArray<engine::components::Position> &positions, engine::ecs::SparseArray<engine::components::Rectangle> &rectangles,
                            engine::ecs::SparseArray<graphic::components::Hoverable> &hovers, engine::ecs::SparseArray<graphic::components::Focusable> &focus,
                            engine::ecs::SparseArray<graphic::components::MenuID> &menuIds) -> void;

        private:
            /**
             * @brief Shared pointer to the input interface
             */
            std::shared_ptr<graphic::library::IInput> _input;

            /**
             * @brief If is azerty
             */
            bool _isAzerty;
    };
}
