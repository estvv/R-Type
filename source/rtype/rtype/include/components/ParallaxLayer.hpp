/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ParallaxLayer
*/

#pragma once

namespace rtype::components
{
    class ParallaxLayer
    {
        public:
            /**
             * @brief Construct a new Parallax Layer object
             *
             * @param speed The speed of the parallax layer
             */
            ParallaxLayer(float speed);

            /**
             * @brief Construct a new ParallaxLayer object
             *
             * @param other The ParallaxLayer to copy
             */
            ParallaxLayer(const ParallaxLayer &other) = default;

            /**
             * @brief Construct a new ParallaxLayer object
             *
             * @param other The ParallaxLayer to move
             */
            ParallaxLayer(ParallaxLayer &&other) noexcept = default;

            /**
             * @brief Destroy the ParallaxLayer object
             */
            ~ParallaxLayer() = default;

            /**
             * @brief Assignment operator
             *
             * @param other The ParallaxLayer to copy
             * @return The updated ParallaxLayer
             */
            auto operator=(const ParallaxLayer &other) -> ParallaxLayer &;

            /**
             * @brief Assignment operator
             *
             * @param other The ParallaxLayer to move
             * @return The updated ParallaxLayer
             */
            auto operator=(ParallaxLayer &&other) noexcept -> ParallaxLayer &;

            /**
             * @brief Equality operator
             *
             * @param other The ParallaxLayer to compare
             * @return true if equal, false otherwise
             */
            auto operator==(const ParallaxLayer &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other The ParallaxLayer to compare
             * @return true if not equal, false otherwise
             */
            auto operator!=(const ParallaxLayer &other) const noexcept -> bool;

            /**
             * @brief Get the Speed of the parallax layer
             *
             * @return The speed of the parallax layer
             */
            [[nodiscard]] auto getSpeed(void) const noexcept -> float;

            /**
             * @brief Set the Speed of the parallax layer
             *
             * @param speed The new speed of the parallax layer
             */
            auto setSpeed(float speed) -> void;

        private:
            /**
             * @brief The speed of the parallax layer
             *
             */
            float _speed;
    };
}
