/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Hitbox.hpp
*/

#include <cstdint>

#pragma once

enum HITBOX_TYPE : std::uint8_t
{
    NONE
};

namespace rtype::components
{
    class Hitbox
    {
        public:
            /**
             * @brief Construct a new Hitbox object
             *
             * @param entity entity
             */
            Hitbox(float width, float height, HITBOX_TYPE type);

            /**
             * @brief Destroy the Hitbox object
             */
            ~Hitbox() = default;

            /**
             * @brief Construct a new Hitbox object
             *
             * @param other the hitbox to copy
             */
            Hitbox(const Hitbox &other) = default;

            /**
             * @brief Construct a new Hitbox object
             *
             * @param other the hitbox to move
             */
            Hitbox(Hitbox &&other) noexcept = default;

            /**
             * @brief Assignment operator
             *
             * @param other the hitbox to copy
             * @return Hitbox&
             */
            auto operator=(const Hitbox &other) -> Hitbox &;

            /**
             * @brief Assignment operator
             *
             * @param other the hitbox to move
             * @return Hitbox&
             */
            auto operator=(Hitbox &&other) noexcept -> Hitbox &;

            /**
             * @brief Equality operator
             *
             * @param other the Hitbox to compare
             * @return true if the hitbox are equal
             * @return false if the hitbox are not equal
             */
            auto operator==(const Hitbox &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other the Hitbox to compare
             * @return true if the hitbox are not equal
             * @return false if the hitbox are equal
             */
            auto operator!=(const Hitbox &other) const noexcept -> bool;

            /**
             * @brief Get the width object
             *
             * @return width
             */
            [[nodiscard]] auto getWidth(void) const noexcept -> float;

            /**
             * @brief Set the width object
             *
             * @param width new width
             */
            auto setWidth(float width) -> void;

            /**
             * @brief Get the height object
             *
             * @return height
             */
            [[nodiscard]] auto getHeight(void) const noexcept -> float;

            /**
             * @brief Set the height object
             *
             * @param height new height
             */
            auto setHeight(float height) -> void;

            /**
             * @brief Get the type object
             *
             * @return type
             */
            [[nodiscard]] auto getType(void) const noexcept -> HITBOX_TYPE;

            /**
             * @brief Set the type object
             *
             * @param type new type
             */
            auto setType(HITBOX_TYPE type) -> void;

        private:
            /**
             * @brief width element
             */
            float _width;

            /**
             * @brief height element
             */
            float _height;

            /**
             * @brief type element
             */
            HITBOX_TYPE _type;
    };
}
