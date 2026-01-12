
/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AIPattern
*/

#pragma once

#include <cstdint>
#include "Timer.hpp"

namespace server::components
{
    enum class AIPatternType : uint8_t
    {
        NONE = 0,
        VERTICAL = 1 << 0,
        SHOOT_ON_SIGHT = 1 << 1,
        TRACKER = 1 << 2
    };

    inline auto operator|(AIPatternType a, AIPatternType b) -> AIPatternType
    {
        return static_cast<AIPatternType>(static_cast<uint8_t>(a) | static_cast<uint8_t>(b));
    }

    inline auto operator&(AIPatternType a, AIPatternType b) -> bool
    {
        return static_cast<bool>(static_cast<uint8_t>(a) & static_cast<uint8_t>(b));
    }

    inline auto operator|=(AIPatternType &a, AIPatternType b) -> AIPatternType &
    {
        a = a | b;
        return a;
    }

    class AIPattern
    {
        public:
            /**
             * @brief Construct a new AIPattern object
             *
             * @param type pattern type
             */
            AIPattern(AIPatternType type);

            /**
             * @brief Copy constructor
             *
             * @param other AIPattern to copy
             */
            AIPattern(const AIPattern &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other AIPattern to move
             */
            AIPattern(AIPattern &&other) noexcept;

            /**
             * @brief Destroy the AIPattern object
             */
            ~AIPattern() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other AIPattern to copy
             * @return The reference of the updated AIPattern object
             */
            auto operator=(const AIPattern &other) -> AIPattern &;

            /**
             * @brief Move assignment operator
             *
             * @param other AIPattern to move
             * @return The reference of the updated AIPattern object
             */
            auto operator=(AIPattern &&other) noexcept -> AIPattern &;

            /**
             * @brief Bitwise OR operator
             *
             * @param other AIPatternType to OR with
             * @return Resulting AIPatternType
             */
            auto operator|(AIPatternType other) -> AIPatternType;

            /**
             * @brief Bitwise AND operator
             *
             * @param other AIPatternType to AND with
             * @return true if the pattern includes the other type, false otherwise
             */
            auto operator&(AIPatternType other) -> bool;

            /**
             * @brief Bitwise OR assignment operator
             *
             * @param other AIPatternType to OR with
             * @return The reference of the updated AIPattern object
             */
            auto operator|=(AIPatternType other) -> AIPatternType &;

            /**
             * @brief Get the Type object
             *
             * @return AIPatternType
             */
            auto getType(void) const -> AIPatternType;

            /**
             * @brief Get the Start X object
             *
             * @return float
             */
            auto getStartX(void) const -> float;

            /**
             * @brief Get the Start Y object
             *
             * @return float
             */
            auto getStartY(void) const -> float;

            /**
             * @brief Set the Start X object
             *
             * @param x
             */
            auto setStartX(float x) -> void;

            /**
             * @brief Set the Start Y object
             *
             * @param y
             */
            auto setStartY(float y) -> void;

            /**
             * @brief Get the Tracking Time object
             *
             * @return double
             */
            auto getTrackingTime(void) const -> double;

            /**
             * @brief Add time to the tracking timer
             *
             * @param time
             */
            auto addTrackerTime(double time) -> void;

            /**
             * @brief Reset the tracking timer
             */
            auto resetTrackingTime(void) -> void;

        private:
            /**
             * @brief pattern type
             */
            AIPatternType _type;

            /**
             * @brief start x position
             */
            float _startX;

            /**
             * @brief start y position
             */
            float _startY;

            /**
             * @brief tracking time for tracker pattern
             */
            double _trackerTime;
    };
}
