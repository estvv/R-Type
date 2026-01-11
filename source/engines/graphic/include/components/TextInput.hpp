/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** TextInput.hpp
*/

#pragma once

#include <string>

namespace graphic::components
{
    class TextInput
    {
        public:
            /**
             * @brief Construct a new Text Input object
             *
             * @param maxLen maximum length of the input string
             * @param value initial value of the input string
             */
            TextInput(std::size_t maxLen = 16, const std::string &value = "");

            /**
             * @brief Copy constructor
             *
             * @param other the TextInput to copy
             */
            TextInput(const TextInput &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other the TextInput to move
             */
            TextInput(TextInput &&other) noexcept;

            /**
             * @brief Destroy the Text Input object
             */
            ~TextInput() = default;

            /**
             * @brief Assignment operator
             *
             * @param other the TextInput to copy
             * @return Reference to the assigned TextInput object
             */
            auto operator=(const TextInput &other) -> TextInput &;

            /**
             * @brief Assignment operator
             *
             * @param other the TextInput to move
             * @return Reference to the assigned TextInput object
             */
            auto operator=(TextInput &&other) noexcept -> TextInput &;

            /**
             * @brief Get the current value of the input
             *
             * @return const std::string& current value
             */
            auto getValue(void) const -> const std::string &;

            /**
             * @brief Set the value of the input
             *
             * @param value new value
             */
            auto setValue(const std::string &value) -> void;

            /**
             * @brief Get the maximum length allowed for this input
             *
             * @return std::size_t max length
             */
            auto getMaxLen(void) const -> std::size_t;

        private:
            /**
             * @brief Input value
             */
            std::string _value;

            /**
             * @brief Maximum allowed length
             */
            std::size_t _maxLen;
    };
}
