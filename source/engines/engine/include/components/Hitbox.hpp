/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Hitbox
*/

#pragma once

#include <cmath>
#include <cstdint>
#include "math/Vector2D.hpp"

enum HITBOX_TYPE : std::uint8_t
{
    NONE,
    ENEMY,
    ALLY,
    PLAYER,
    BULLET,
    WALL
};

namespace engine::components
{
    /**
     * @brief Represents a Hitbox for game entities
     */
    class Hitbox
    {
        public:
            /**
             * @brief Construct a new Hitbox object
             *
             * @param width The width of the Hitbox
             * @param height The height of the Hitbox
             */
            Hitbox(float width, float height, float xOffset, float yOffset, HITBOX_TYPE type);

            /**
             * @brief Construct a new Hitbox object
             *
             * @param size The size of the Hitbox
             * @param offset The offset of the Hitbox
             * @param type The type of the Hitbox
             */
            Hitbox(engine::math::Vector2D<float> size, engine::math::Vector2D<float> offset, HITBOX_TYPE type);

            /**
             * @brief Copy constructor
             *
             * @param other The Hitbox to copy
             */
            Hitbox(const Hitbox &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Hitbox to move
             */
            Hitbox(Hitbox &&other) noexcept;

            /**
             * @brief Destroy the Hitbox object
             */
            ~Hitbox() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Hitbox to copy
             * @return The updated Hitbox
             */
            auto operator=(const Hitbox &other) -> Hitbox &;

            /**
             * @brief Assignment operator
             *
             * @param other The Hitbox to move
             * @return The updated Hitbox
             */
            auto operator=(Hitbox &&other) noexcept -> Hitbox &;

            /**
             * @brief Get the Width of the Hitbox
             *
             * @return The width of the Hitbox
             */
            auto getWidth(void) const -> float;

            /**
             * @brief Get the Height of the Hitbox
             *
             * @return The height of the Hitbox
             */
            auto getHeight(void) const -> float;

            /**
             * @brief Get the Size of the Hitbox
             *
             * @return The size of the Hitbox
             */
            auto getSize(void) const -> engine::math::Vector2D<float>;

            /**
             * @brief Get the X Offset of the Hitbox
             *
             * @return The x offset of the Hitbox
             */
            auto getXOffset(void) const -> float;

            /**
             * @brief Get the Y Offset of the Hitbox
             *
             * @return The y offset of the Hitbox
             */
            auto getYOffset(void) const -> float;

            /**
             * @brief Get the Offset of the Hitbox
             *
             * @return The offset of the Hitbox
             */
            auto getOffset(void) const -> engine::math::Vector2D<float>;

            /**
             * @brief Get the type object
             *
             * @return type
             */
            auto getType(void) const -> HITBOX_TYPE;

            /**
             * @brief Check if the Hitbox is active
             *
             * @return true if the Hitbox is active
             * @return false otherwise
             */
            auto isActive(void) const -> bool;

            /**
             * @brief Set the Width of the Hitbox
             *
             * @param width The new width of the Hitbox
             */
            auto setWidth(float width) -> void;

            /**
             * @brief Set the Height of the Hitbox
             *
             * @param height The new height of the Hitbox
             */
            auto setHeight(float height) -> void;

            /**
             * @brief Set the Size of the Hitbox
             *
             * @param size The new size of the Hitbox
             */
            auto setSize(const engine::math::Vector2D<float> &size) -> void;

            /**
             * @brief Set the X Offset of the Hitbox
             *
             * @param xOffset The new x offset of the Hitbox
             */
            auto setXOffset(float xOffset) -> void;

            /**
             * @brief Set the Y Offset of the Hitbox
             *
             * @param yOffset The new y offset of the Hitbox
             */
            auto setYOffset(float yOffset) -> void;

            /**
             * @brief Set the Offset of the Hitbox
             *
             * @param offset The new offset of the Hitbox
             */
            auto setOffset(const engine::math::Vector2D<float> &offset) -> void;

            /**
             * @brief Set the type object
             *
             * @param type new type
             */
            auto setType(HITBOX_TYPE type) -> void;

            /**
             * @brief Set the active state of the Hitbox
             *
             * @param active The new active state of the Hitbox
             */
            auto setActive(bool active) -> void;

        private:
            /**
             * @brief The size of the Hitbox
             */
            engine::math::Vector2D<float> _size;

            /**
             * @brief The offset of the Hitbox
             */
            engine::math::Vector2D<float> _offset;

            /**
             * @brief type element
             */
            HITBOX_TYPE _type;

            /**
             * @brief The active state of the Hitbox
             */
            bool _active;
    };
}
