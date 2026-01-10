/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** Range
*/

#pragma once

namespace rtype::components
{
    class Range
    {
        public:
            /**
             * @brief Construct a new Range object
             *
             * @param max
             */
            Range(float max);

            /**
             * @brief Copy constructor
             *
             * @param other The Range to copy
             */
            Range(const Range &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Range to move
             */
            Range(Range &&other) noexcept;

            /**
             * @brief Destroy the Range object
             */
            ~Range() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Range to copy
             * @return Reference to the updated Range
             */
            auto operator=(const Range &other) -> Range &;

            /**
             * @brief Move assignment operator
             *
             * @param other The Range to move
             * @return Reference to the updated Range
             */
            auto operator=(Range &&other) noexcept -> Range &;

            /**
             * @brief Get the Max object
             *
             * @return max
             */
            auto getMax() const -> float;

            /**
             * @brief Set the Max object
             *
             * @param max
             */
            auto setMax(float max) -> void;

        private:
            /**
             * @brief The max value
             */
            float _max;
    };
}
