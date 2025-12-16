/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityAI.hpp
*/

#pragma once

namespace rtype::components
{
    class EntityAI
    {
        public:
            /**
             * @brief Construct a new EntityAI object with require values
             *
             * @param minY min y
             * @param maxY max y
             * @param frequency frequency
             */
            EntityAI(float minY, float maxY, float frequency);

            /**
             * @brief Destroy the EntityAI object
             */
            ~EntityAI() = default;

            /**
             * @brief Get min y object
             *
             * @return minY
             */
            auto getMinY() const -> float;

            /**
             * @brief Get max y object
             *
             * @return maxY
             */
            auto getMaxY() const -> float;

            /**
             * @brief Get frequency object
             *
             * @return frequency
             */
            auto getFrequency() const -> float;

            /**
             * @brief Get timer object
             *
             * @return timer
             */
            auto getTimer() const -> float;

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
