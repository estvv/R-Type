/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Type
*/

#pragma once

#include <cstdint>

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
            Type(uint8_t id);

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
            Type(Type &&other) noexcept;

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
             * @return The type ID
             */
            auto getType(void) const -> uint8_t;

            /**
             * @brief Set the Type ID
             *
             * @param id The new type ID
             */
            auto setType(uint8_t id) -> void;

        private:
            /**
             * @brief The type ID
             */
            uint8_t _id;
    };
}
