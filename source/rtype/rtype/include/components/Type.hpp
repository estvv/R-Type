/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Type
*/

#pragma once

namespace rtype::components
{
    class Type
    {
        public:
            /**
             * @brief Construct a new Type component
             *
             * @param id The type ID
             */
            Type(int id);

            /**
             * @brief Copy constructor
             *
             * @param other The other Type component to copy
             */
            Type(const Type &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The other Type component to move
             */
            Type(Type &&other) noexcept = default;

            /**
             * @brief Destroy the Type component
             */
            ~Type() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other The other Type component to copy
             * @return Type& Reference to this Type component
             */
            auto operator=(const Type &other) -> Type &;

            /**
             * @brief Move assignment operator
             *
             * @param other The other Type component to move
             * @return Type& Reference to this Type component
             */
            auto operator=(Type &&other) noexcept -> Type &;

            /**
             * @brief Get the Type ID
             *
             * @return int The type ID
             */
            auto getType(void) const -> int;

            /**
             * @brief Set the Type ID
             *
             * @param id The new type ID
             */
            auto setType(int id) -> void;

        private:
            /**
             * @brief The type ID
             */
            int _id;
    };
}
