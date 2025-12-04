/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Argument
*/

#pragma once

#include <any>
#include <climits>
#include <iostream>

namespace engine::arguments
{
    /**
     * @brief Represents a command-line argument
     */
    class Argument
    {
        public:
            /**
             * @brief Construct a new Argument object
             *
             * @param shortFlag The short flag of the argument
             * @param longFlag The long flag of the argument
             * @param help The help message of the argument
             * @param defaultValue The default value of the argument
             * @param fill Whether the argument is positional
             */
            Argument(const std::string &shortFlag, const std::string &longFlag = "", const std::string &help = "", const std::any &defaultValue = std::any(), bool fill = false);

            /**
             * @brief Construct a new Argument object
             *
             * @param index The index of the positional argument
             * @param flag The flag of the argument
             * @param help The help message of the argument
             * @param defaultValue The default value of the argument
             * @param fill Whether the argument is positional
             */
            Argument(int index, const std::string &flag = "", const std::string &help = "", const std::any &defaultValue = std::any(), bool fill = false);

            /**
             * @brief Copy constructor
             *
             * @param argument The argument to copy
             */
            Argument(const Argument &argument) = default;

            /**
             * @brief Move constructor
             *
             * @param argument The argument to move
             */
            Argument(Argument &&argument) noexcept = default;

            /**
             * @brief Destroy the Argument object
             */
            ~Argument() = default;

            /**
             * @brief Get the Short Flag object
             *
             * @return The short flag of the argument
             */
            [[nodiscard]] auto getShortFlag(void) const -> const std::string &;

            /**
             * @brief Get the Long Flag object
             *
             * @return The long flag of the argument
             */
            [[nodiscard]] auto getLongFlag(void) const -> const std::string &;

            /**
             * @brief Get the Help object
             *
             * @return The help message of the argument
             */
            [[nodiscard]] auto getHelp(void) const -> const std::string &;

            /**
             * @brief Get the Value object
             *
             * @return The value of the argument
             */
            [[nodiscard]] auto getValue(void) const -> const std::any &;

            /**
             * @brief Get the Index object
             *
             * @return The index of the argument
             */
            [[nodiscard]] auto getIndex(void) const -> int;

            /**
             * @brief Check if the argument is positional
             *
             * @return true if the argument is positional, false otherwise
             */
            [[nodiscard]] auto isFill(void) const -> bool;

            /**
             * @brief Set the Value object
             *
             * @param value The new value of the argument
             */
            auto setValue(const std::any &value) -> void;

            /**
             * @brief Assignment operator
             *
             * @param argument The argument to assign
             * @return The assigned argument
             */
            auto operator=(const Argument &argument) -> Argument & = default;

            /**
             * @brief Move assignment operator
             *
             * @param argument The argument to move assign
             * @return The moved assigned argument
             */
            auto operator=(Argument &&argument) noexcept -> Argument & = default;

            /**
             * @brief Convert the argument value to a specific type
             *
             * @tparam T The type to convert to
             * @return The converted value
             */
            template <typename T>
            auto as(void) const -> T;

        private:
            /**
             * @brief The index of the argument
             */
            int _index;

            /**
             * @brief The short flag of the argument
             */
            std::string _shortFlag;

            /**
             * @brief The long flag of the argument
             */
            std::string _longFlag;

            /**
             * @brief The help message of the argument
             */
            std::string _help;

            /**
             * @brief The value of the argument
             */
            std::any _value;

            /**
             * @brief Whether the argument is given as a positional argument
             */
            bool _fill;
    };
}

#include "arguments/Argument.tpp"
