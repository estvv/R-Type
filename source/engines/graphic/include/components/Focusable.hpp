/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Focusable.hpp
*/

#pragma once

namespace graphic::components
{
    class Focusable
    {
        public:
            /**
             * @brief Construct a new Focusable object
             *
             * @param focused initial focus state (default: false)
             */
            Focusable(bool focused = false);

            /**
             * @brief Copy constructor
             *
             * @param other the Focusable to copy
             */
            Focusable(const Focusable &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other the Focusable to move
             */
            Focusable(Focusable &&other) noexcept;

            /**
             * @brief Destroy the Focusable object
             */
            ~Focusable() = default;

            /**
             * @brief Assignment operator
             *
             * @param other the Focusable to copy
             * @return Reference to the assigned Focusable object
             */
            auto operator=(const Focusable &other) -> Focusable &;

            /**
             * @brief Assignment operator
             *
             * @param other the Focusable to move
             * @return Reference to the assigned Focusable object
             */
            auto operator=(Focusable &&other) noexcept -> Focusable &;

            /**
             * @brief Check if the entity is focused
             *
             * @return true if focused, false otherwise
             */
            auto isFocused(void) const -> bool;

            /**
             * @brief Set the focus state
             *
             * @param focused new focus state
             */
            auto setFocused(bool focused) -> void;

        private:
            /**
             * @brief Focus state
             */
            bool _focused;
    };
}
