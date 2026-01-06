/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Collider
*/

#pragma once

#include <cmath>
#include <cstdint>
#include "math/Vector2D.hpp"

enum HITBOX_TYPE : uint8_t
{
    NONE,
    WALL,
    ALLY,
    ALLY_BULLET,
    ALLY_POWERUP,
    ENEMY,
    ENEMY_BULLET
};


enum CollisionSide : uint8_t
{
    NORTH,
    SOUTH,
    EAST,
    WEST
};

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
            Collider(float width, float height, float xOffset, float yOffset, HITBOX_TYPE type);

            /**
             * @brief Construct a new Collider object
             *
             * @param size The size of the collider
             * @param offset The offset of the collider
             * @param type The type of the collider
             */
            Collider(engine::math::Vector2D<float> size, engine::math::Vector2D<float> offset, HITBOX_TYPE type);

            /**
             * @brief Copy constructor
             *
             * @param other The Collider to copy
             */
            Collider(const Collider &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Collider to move
             */
            Collider(Collider &&other) noexcept;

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
             * @brief Get the Width of the collider
             *
             * @return The width of the collider
             */
            auto getWidth(void) const -> float;

            /**
             * @brief Get the Height of the collider
             *
             * @return The height of the collider
             */
            auto getHeight(void) const -> float;

            /**
             * @brief Get the Size of the collider
             *
             * @return The size of the collider
             */
            auto getSize(void) const -> engine::math::Vector2D<float>;

            /**
             * @brief Get the X Offset of the collider
             *
             * @return The x offset of the collider
             */
            auto getXOffset(void) const -> float;

            /**
             * @brief Get the Y Offset of the collider
             *
             * @return The y offset of the collider
             */
            auto getYOffset(void) const -> float;

            /**
             * @brief Get the Offset of the collider
             *
             * @return The offset of the collider
             */
            auto getOffset(void) const -> engine::math::Vector2D<float>;

            /**
             * @brief Get the type object
             *
             * @return type
             */
            auto getType(void) const -> HITBOX_TYPE;

            /**
             * @brief Check if the collider is active
             *
             * @return true if the collider is active
             * @return false otherwise
             */
            auto isActive(void) const -> bool;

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
             * @brief Set the Size of the collider
             *
             * @param size The new size of the collider
             */
            auto setSize(const engine::math::Vector2D<float> &size) -> void;

            /**
             * @brief Set the X Offset of the collider
             *
             * @param xOffset The new x offset of the collider
             */
            auto setXOffset(float xOffset) -> void;

            /**
             * @brief Set the Y Offset of the collider
             *
             * @param yOffset The new y offset of the collider
             */
            auto setYOffset(float yOffset) -> void;

            /**
             * @brief Set the Offset of the collider
             *
             * @param offset The new offset of the collider
             */
            auto setOffset(const engine::math::Vector2D<float> &offset) -> void;

            /**
             * @brief Set the type object
             *
             * @param type new type
             */
            auto setType(HITBOX_TYPE type) -> void;

            /**
             * @brief Set the active state of the collider
             *
             * @param active The new active state of the collider
             */
            auto setActive(bool active) -> void;

        private:
            /**
             * @brief The size of the hitbox
             */
            engine::math::Vector2D<float> _size;

            /**
             * @brief The offset of the hitbox
             */
            engine::math::Vector2D<float> _offset;

            /**
             * @brief type element
             */
            HITBOX_TYPE _type;

            /**
             * @brief The active state of the collider
             */
            bool _active;
    };
}
