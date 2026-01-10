/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** Rate
*/

#pragma once

namespace rtype::components
{
    class Rate
    {
        public:
            /**
             * @brief Construct a new Rate object
             *
             * @param rate
             */
            Rate(float rate);

            /**
             * @brief Copy constructor
             *
             * @param other The Rate to copy
             */
            Rate(const Rate &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Rate to move
             */
            Rate(Rate &&other) noexcept;

            /**
             * @brief Destroy the Rate object
             */
            ~Rate() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Rate to copy
             * @return Reference to the updated Rate
             */
            auto operator=(const Rate &other) -> Rate &;

            /**
             * @brief Move assignment operator
             *
             * @param other The Rate to move
             * @return Reference to the updated Rate
             */
            auto operator=(Rate &&other) noexcept -> Rate &;

            /**
             * @brief Get the Rate object
             *
             * @return rate
             */
            auto getRate() const -> float;

            /**
             * @brief Set the Rate object
             *
             * @param rate
             */
            auto setRate(float rate) -> void;

        private:
            /**
             * @brief The rate value
             */
            float _rate;
    };
}
