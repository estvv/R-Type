/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Hoverable.hpp
*/

#pragma once

namespace graphic::components
{
    class Hoverable
    {
        public:
            /**
             * @brief Construct a new Hoverable object
             *
             * @param hovered initial hover state (default: false)
             */
            Hoverable(bool hovered = false);

            /**
             * @brief Copy constructor
             *
             * @param other the Hoverable to copy
             */
            Hoverable(const Hoverable &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other the Hoverable to move
             */
            Hoverable(Hoverable &&other) noexcept;

            /**
             * @brief Destroy the Hoverable object
             */
            ~Hoverable() = default;

            /**
             * @brief Assignment operator
             *
             * @param other the Hoverable to copy
             * @return Reference to the assigned Hoverable object
             */
            auto operator=(const Hoverable &other) -> Hoverable &;

            /**
             * @brief Assignment operator
             *
             * @param other the Hoverable to move
             * @return Reference to the assigned Hoverable object
             */
            auto operator=(Hoverable &&other) noexcept -> Hoverable &;

            /**
             * @brief Check if the entity is hovered
             *
             * @return true if hovered, false otherwise
             */
            auto isHovered(void) const -> bool;

            /**
             * @brief Set the hover state
             *
             * @param hovered new hover state
             */
            auto setHovered(bool hovered) -> void;

        private:
            /**
             * @brief Hover state
             */
            bool _hovered;
    };
}
