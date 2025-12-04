/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Collider
*/

#pragma once

namespace rtype::components
{
    /**
     * @brief Represents a collider for game entities
     */
    class Collider
    {
        public:
            /**
             * @brief Construct a new Collider object
             *
             * @param width The width of the collider
             * @param height The height of the collider
             */
            Collider(float width, float height);

            /**
             * @brief Construct a new Collider object
             *
             * @param other The Collider to copy
             */
            Collider(const Collider &other) = default;

            /**
             * @brief Construct a new Collider object
             *
             * @param other The Collider to move
             */
            Collider(Collider &&other) noexcept = default;

            /**
             * @brief Destroy the Collider object
             */
            ~Collider() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Collider to copy
             * @return The updated Collider
             */
            auto operator=(const Collider &other) -> Collider &;

            /**
             * @brief Assignment operator
             *
             * @param other The Collider to move
             * @return The updated Collider
             */
            auto operator=(Collider &&other) noexcept -> Collider &;

            /**
             * @brief Equality operator
             *
             * @param other The Collider to compare
             * @return true if equal, false otherwise
             */
            auto operator==(const Collider &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other The Collider to compare
             * @return true if not equal, false otherwise
             */
            auto operator!=(const Collider &other) const noexcept -> bool;

            /**
             * @brief Get the Width of the collider
             *
             * @return The width of the collider
             */
            [[nodiscard]] auto getWidth(void) const noexcept -> float;

            /**
             * @brief Get the Height of the collider
             *
             * @return The height of the collider
             */
            [[nodiscard]] auto getHeight(void) const noexcept -> float;

            /**
             * @brief Get the Tag of the collider
             *
             * @return The tag of the collider
             */
            [[nodiscard]] auto getTag(void) const noexcept -> int;

            /**
             * @brief Check if the collider is active
             *
             * @return true if active, false otherwise
             */
            [[nodiscard]] auto isActive(void) const noexcept -> bool;

            /**
             * @brief Set the Width of the collider
             *
             * @param width The new width of the collider
             */
            auto setWidth(float width) -> void;

            /**
             * @brief Set the Height of the collider
             *
             * @param height The new height of the collider
             */
            auto setHeight(float height) -> void;

            /**
             * @brief Set the Tag of the collider
             *
             * @param tag The new tag of the collider
             */
            auto setTag(int tag) -> void;

            /**
             * @brief Set the active state of the collider
             *
             * @param active The new active state of the collider
             */
            auto setActive(bool active) -> void;

        private:
            /**
             * @brief The width of the collider
             */
            float _width;

            /**
             * @brief The height of the collider
             */
            float _height;

            /**
             * @brief The tag of the collider
             */
            int _tag;

            /**
             * @brief The active state of the collider
             */
            bool _active;
    };
}
