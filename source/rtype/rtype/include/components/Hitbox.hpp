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

namespace rtype::components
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
             * @param margingTop The top margin of the Hitbox
             * @param margingRight The right margin of the Hitbox
             * @param margingBottom The bottom margin of the Hitbox
             * @param margingLeft The left margin of the Hitbox
             * @param type The type of the Hitbox
             */
            Hitbox(float margingTop, float margingRight, float margingBottom, float margingLeft, HITBOX_TYPE type);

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
             * @brief Get the Top Margin object
             *
             * @return The top margin of the Hitbox
             */
            auto getTopMargin(void) const -> float;

            /**
             * @brief Get the Right Margin object
             *
             * @return The right margin of the Hitbox
             */
            auto getRightMargin(void) const -> float;

            /**
             * @brief Get the Bottom Margin object
             *
             * @return The bottom margin of the Hitbox
             */
            auto getBottomMargin(void) const -> float;

            /**
             * @brief Get the Left Margin object
             *
             * @return The left margin of the Hitbox
             */
            auto getLeftMargin(void) const -> float;

            /**
             * @brief Get the type object
             *
             * @return type
             */
            auto getType(void) const -> HITBOX_TYPE;


            /**
             * @brief Get the top margin of the Hitbox
             *
             * @return The top margin of the Hitbox
             */
            auto setTopMargin(float topMargin) -> void;

            /**
             * @brief Set the Right Margin of the Hitbox
             *
             * @param rightMargin The new right margin of the Hitbox
             */
            auto setRightMargin(float rightMargin) -> void;

            /**
             * @brief Set the Bottom Margin of the Hitbox
             *
             * @param bottomMargin The new bottom margin of the Hitbox
             */
            auto setBottomMargin(float bottomMargin) -> void;

            /**
             * @brief Set the Left Margin of the Hitbox
             *
             * @param leftMargin The new left margin of the Hitbox
             */
            auto setLeftMargin(float leftMargin) -> void;

            /**
             * @brief Set the type object
             *
             * @param type new type
             */
            auto setType(HITBOX_TYPE type) -> void;

        private:
            /**
             * @brief top margin
             */
            float _topMargin;

            /**
             * @brief right margin
             */
            float _rightMargin;

            /**
             * @brief bottom margin
             */
            float _bottomMargin;

            /**
             * @brief left margin
             */
            float _leftMargin;

            /**
             * @brief type element
             */
            HITBOX_TYPE _type;
    };
}
