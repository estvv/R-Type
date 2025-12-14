/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Scale
*/

#pragma once

namespace game::components
{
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
