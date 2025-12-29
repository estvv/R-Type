/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Clickable
*/

#pragma once

#include <string>

namespace client::components
{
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
             * @brief Construct a new Clickable object
             *
             * @param other The Clickable to copy
             */
            Clickable(const Clickable &other) = default;

            /**
             * @brief Construct a new Clickable object
             *
             * @param other The Clickable to move
             */
            Clickable(Clickable &&other) noexcept = default;

            /**
             * @brief Destroy the Clickable object
             */
            ~Clickable() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Clickable to copy
             * @return The updated Clickable
             */
            auto operator=(const Clickable &other) -> Clickable &;

            /**
             * @brief Assignment operator
             *
             * @param other The Clickable to move
             * @return The updated Clickable
             */
            auto operator=(Clickable &&other) noexcept -> Clickable &;

            /**
             * @brief Equality operator
             *
             * @param other The Clickable to compare
             * @return true if equal, false otherwise
             */
            auto operator==(const Clickable &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other The Clickable to compare
             * @return true if not equal, false otherwise
             */
            auto operator!=(const Clickable &other) const noexcept -> bool;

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
