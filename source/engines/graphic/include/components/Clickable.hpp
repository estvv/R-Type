/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Clickable
*/

#pragma once

#include <string>

namespace graphic::components
{
    /**
     * @brief Represents a clickable UI element
     */
    class Clickable
    {
        public:
            /**
             * @brief Construct a new Clickable object
             *
             * @param speed The speed of the clickable
             */
            Clickable(const std::string &callback);

            /**
             * @brief Copy constructor
             *
             * @param other the clickable to copy
             */
            Clickable(const Clickable &clickable) = default;

            /**
             * @brief Move constructor
             *
             * @param other the clickable to move
             */
            Clickable(Clickable &&clickable) noexcept;

            /**
             * @brief Destroy the Clickable object
             */
            ~Clickable() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other the clickable to copy
             * @return the assigned clickable
             */
            auto operator=(const Clickable &clickable) -> Clickable &;

            /**
             * @brief Move assignment operator
             *
             * @param other the clickable to move
             * @return the assigned clickable
             */
            auto operator=(Clickable &&clickable) noexcept -> Clickable &;

            /**
             * @brief Get the Callback action
             *
             * @return The callback action when clicked
             */
            auto getCallback(void) const -> const std::string &;

            /**
             * @brief Set the Callback action
             *
             * @param callback The new callback action when clicked
             */
            auto setCallback(const std::string &callback) -> void;

        private:
            /**
             * @brief The callback action when clicked
             */
            std::string _callback;
    };
}
