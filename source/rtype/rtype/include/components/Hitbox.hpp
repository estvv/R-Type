/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Hitbox
*/

#pragma once

#include <cmath>
#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>
#include "math/Vector2D.hpp"

namespace rtype::components
{
    enum class HitboxType : uint8_t
    {
        NONE = 0,
        WALL = 1 << 0,
        ALLY = 1 << 1,
        ALLY_BULLET = 1 << 2,
        ALLY_POWERUP = 1 << 3,
        ENEMY = 1 << 4,
        ENEMY_BULLET = 1 << 5,
        PICKUP = 1 << 6
    };

    inline auto operator|(HitboxType a, HitboxType b) -> HitboxType
    {
        return static_cast<HitboxType>(static_cast<uint16_t>(a) | static_cast<uint16_t>(b));
    }

    inline auto operator&(HitboxType a, HitboxType b) -> HitboxType
    {
        return static_cast<HitboxType>(static_cast<uint16_t>(a) & static_cast<uint16_t>(b));
    }

    inline auto operator!(HitboxType a) -> bool
    {
        return static_cast<uint16_t>(a) == 0;
    }

    inline auto operator|=(HitboxType &a, HitboxType b) -> HitboxType &
    {
        a = a | b;
        return a;
    }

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
             * @param mask The collision mask of the Hitbox (default: NONE)
             */
            Hitbox(float margingTop, float margingRight, float margingBottom, float margingLeft, HitboxType type, HitboxType mask = HitboxType::NONE);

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
             * @brief Add margins for a specific state
             *
             * @param state The state identifier
             * @param topMargin The top margin for the state
             * @param rightMargin The right margin for the state
             * @param bottomMargin The bottom margin for the state
             * @param leftMargin The left margin for the state
             */
            auto addStateMargins(const std::string &state, float topMargin, float rightMargin, float bottomMargin, float leftMargin) -> void;

            /**
             * @brief Update margins based on the current state
             *
             * @param state The current state identifier
             */
            auto updateStateMargins(const std::string &state) -> void;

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
            auto getType(void) const -> HitboxType;

            /**
             * @brief Get the mask object
             *
             * @return mask
             */
            auto getMask(void) const -> HitboxType;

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
            auto setType(HitboxType type) -> void;

            /**
             * @brief Set the mask object
             *
             * @param mask new mask
             */
            auto setMask(HitboxType mask) -> void;

            /**
             * @brief Check if this hitbox collides with another type
             *
             * @param otherType The type to check against
             * @return true if collision is allowed, false otherwise
             */
            auto collidesWith(HitboxType otherType) const -> bool;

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
            HitboxType _type;

            /**
             * @brief collision mask
             */
            HitboxType _mask;

            /**
             * @brief state-specific margins
             */
            std::unordered_map<std::string, std::vector<float>> _stateMargins;
    };
}
