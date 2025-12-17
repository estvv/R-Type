/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Text
*/

#pragma once

#include <string>
#include "math/ColorRGBA.hpp"

namespace graphic::components
{
    class Text
    {
        public:
            /**
             * @brief Construct a new Text object
             *
             * @param text the text string
             * @param fontSize the font size
             * @param color the text color
             * @param bgColor the background color
             */
            Text(const std::string &text, int fontSize = 10, engine::math::ColorRGBA color = engine::math::DEFAULT_BLACK, engine::math::ColorRGBA bgColor = engine::math::DEFAULT_TRANSPARENT);

            /**
             * @brief Destroy the Text object
             */
            ~Text() = default;

            /**
             * @brief Copy constructor
             *
             * @param other other Text
             */
            Text(const Text &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other other Text
             */
            Text(Text &&other) noexcept = default;

            /**
             * @brief Operator overloads
             *
             * @param other other Text
             * @return reference to this Text
             */
            auto operator=(const Text &other) -> Text & = default;

            /**
             * @brief Operator overloads
             *
             * @param other other Text
             * @return reference to this Text
             */
            auto operator=(Text &&other) noexcept -> Text & = default;

            /**
             * @brief Get the Text string
             *
             * @return the text string
             */
            auto getText(void) const -> std::string;

            /**
             * @brief Get the Font Size
             *
             * @return the font size
             */
            auto getFontSize(void) const -> int;

            /**
             * @brief Get the Color
             *
             * @return the text color
             */
            auto getColor(void) const -> engine::math::ColorRGBA;

            /**
             * @brief Get the Background Color
             *
             * @return the background color
             */
            auto getBackgroundColor(void) const -> engine::math::ColorRGBA;

            /**
             * @brief Set the Text string
             *
             * @param text the text string
             */
            auto setText(const std::string &text) -> void;

            /**
             * @brief Set the Font Size
             *
             * @param fontSize the font size
             */
            auto setFontSize(int fontSize) -> void;

            /**
             * @brief Set the Color
             *
             * @param color the text color
             */
            auto setColor(engine::math::ColorRGBA color) -> void;

            /**
             * @brief Set the Background Color
             *
             * @param bgColor the background color
             */
            auto setBackgroundColor(engine::math::ColorRGBA bgColor) -> void;

        private:
            /**
             * @brief The text string
             */
            std::string _text;

            /**
             * @brief The font size
             */
            int _fontSize;

            /**
             * @brief The text color
             */
            engine::math::ColorRGBA _color;

            /**
             * @brief The background color
             */
            engine::math::ColorRGBA _bgColor;
    };
}
