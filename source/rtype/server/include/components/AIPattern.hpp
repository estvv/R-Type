/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** AIPattern
*/

#pragma once

namespace server::components
{
    class AIPattern
    {
        public:
            /**
             * @brief Construct a new AIPattern object with require values
             *
             * @param minY min y
             * @param maxY max y
             * @param frequency frequency
             */
            AIPattern(float minY, float maxY, float frequency);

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
             * @brief Get min y object
             *
             * @return minY
             */
            auto getMinY(void) const -> float;

            /**
             * @brief Get max y object
             *
             * @return maxY
             */
            auto getMaxY(void) const -> float;

            /**
             * @brief Get frequency object
             *
             * @return frequency
             */
            auto getFrequency(void) const -> float;

            /**
             * @brief Get timer object
             *
             * @return timer
             */
            auto getTimer(void) const -> float;

            /**
             * @brief Set timer value
             *
             * @param timer new timer
             */
            auto setTimer(float timer) -> void;

            /**
             * @brief Decrease timer value
             *
             * @param dt decrease value
             */
            auto decreaseTimer(float dt) -> void;

        private:
            /**
             * @brief min y element
             */
            float _minY;

            /**
             * @brief max y element
             */
            float _maxY;

            /**
             * @brief frequency element
             */
            float _frequency;

            /**
             * @brief timer element
             */
            float _timer;
    };
}
