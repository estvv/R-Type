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
             * @brief Destroy the Clickable object
             */
            ~Clickable() = default;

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
