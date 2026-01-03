/*
** EPITECH PROJECT, 2025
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
             * @brief Destroy the Scale component
             */
            ~Scale() = default;

            /**
             * @brief Overload the multiplication operator to scale a value
             *
             * @param value The value to be scaled
             * @param scale The Scale component
             * @return float The scaled value
             */
            auto operator*(float value) const -> float;

            /**
             * @brief Get the scaling factor
             *
             * @return float The scaling factor
             */
            auto getFactor(void) const -> float;

            /**
             * @brief Set the scaling factor
             *
             * @param factor The new scaling factor
             */
            auto setFactor(float factor) -> void = delete;

        private:
            /**
             * @brief Scaling factor
             */
            float _factor;
    };
}
