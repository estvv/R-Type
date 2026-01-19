/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Scale
*/

#pragma once

namespace engine::components
{
    /**
     * @brief Represents a scaling factor for game entities
     */
    class Scale
    {
        public:
            /**
             * @brief Construct a new Scale component
             *
             * @param factor Scaling factor
             */
            Scale(float factor);

            /**
             * @brief Copy constructor
             *
             * @param other The Scale component to copy from
             */
            Scale(const Scale &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Scale component to move from
             */
            Scale(Scale &&other) noexcept;

            /**
             * @brief Destroy the Scale component
             */
            ~Scale() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other The Scale component to copy from
             * @return Reference to the assigned Scale component
             */
            auto operator=(const Scale &other) -> Scale &;

            /**
             * @brief Move assignment operator
             *
             * @param other The Scale component to move from
             * @return Reference to the assigned Scale component
             */
            auto operator=(Scale &&other) noexcept -> Scale &;

            /**
             * @brief Overload the multiplication operator to scale a value
             *
             * @param value The value to be scaled
             * @param scale The Scale component
             * @return The scaled value
             */
            auto operator*(float value) const -> float;

            /**
             * @brief Get the scaling factor
             *
             * @return The scaling factor
             */
            auto getFactor(void) const -> float;

            /**
             * @brief Set the scaling factor
             *
             * @param factor The new scaling factor
             */
            auto setFactor(float factor) -> void;

        private:
            /**
             * @brief Scaling factor
             */
            float _factor;
    };
}
