/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Highlight.hpp
*/

#pragma once

#include "math/ColorRGBA.hpp"

namespace graphic::components
{
    class Highlight
    {
        public:
            /**
             * @brief Construct a new Highlight object
             *
             * @param enabled initial enabled state (default: true)
             */
            Highlight(bool enabled = true, engine::math::ColorRGBA color = engine::math::DEFAULT_WHITE);

            /**
             * @brief Copy constructor
             *
             * @param other the Highlight to copy
             */
            Highlight(const Highlight &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other the Highlight to move
             */
            Highlight(Highlight &&other) noexcept;

            /**
             * @brief Destroy the Highlight object
             */
            ~Highlight() = default;

            /**
             * @brief Assignment operator
             *
             * @param other the Highlight to copy
             * @return Reference to the assigned Highlight object
             */
            auto operator=(const Highlight &other) -> Highlight &;

            /**
             * @brief Assignment operator
             *
             * @param other the Highlight to move
             * @return Reference to the assigned Highlight object
             */
            auto operator=(Highlight &&other) noexcept -> Highlight &;

            /**
             * @brief Check if the highlight is enabled
             *
             * @return true if enabled, false otherwise
             */
            auto isEnabled(void) const -> bool;

            /**
             * @brief Get the Color of the Highlight
             *
             * @return rgba Highlight color
             */
            auto getColor(void) const -> engine::math::ColorRGBA;

            /**
             * @brief Set the highlight state
             *
             * @param enabled new highlight state
             */
            auto setEnabled(bool enabled) -> void;

            /**
             * @brief Set the Color of the Highlight
             *
             * @param color New color
             */
            auto setColor(engine::math::ColorRGBA color) -> void;

        private:
            /**
             * @brief Highlight state
             */
            bool _enabled;

            /**
             * @brief Highlight color
             */
            engine::math::ColorRGBA _color;
    };
}
