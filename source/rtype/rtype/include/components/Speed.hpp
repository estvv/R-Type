/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Speed
*/

#pragma once

namespace rtype::components
{
    class Speed
    {
        public:
            /**
             * @brief Construct a new Speed object
             *
             * @param speed speed
             */
            Speed(float speed);

            /**
             * @brief Copy constructor
             *
             * @param other The Speed to copy
             */
            Speed(const Speed &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Speed to move
             */
            Speed(Speed &&other) noexcept;

            /**
             * @brief Destroy the Speed object
             */
            ~Speed() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Speed to copy
             * @return Reference to the updated Speed
             */
            auto operator=(const Speed &other) -> Speed &;

            /**
             * @brief Move assignment operator
             *
             * @param other The Speed to move
             * @return Reference to the updated Speed
             */
            auto operator=(Speed &&other) noexcept -> Speed &;

            /**
             * @brief Get the Speed object
             *
             * @return speed
             */
            auto getSpeed(void) const -> float;

            /**
             * @brief Set the Speed object
             *
             * @param speed new speed
             */
            auto setSpeed(float speed) -> void;

        private:
            /**
             * @brief speed element
             */
            float _speed;
    };
}
