/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Layer
*/

#pragma once

namespace engine::components
{
    /**
     * @brief Represents a layering value for game entities
     */
    class Layer
    {
        public:
            /**
             * @brief Construct a new Layer component
             *
             * @param value Scaling value
             */
            Layer(float value);

            /**
             * @brief Destroy the Layer component
             */
            ~Layer() = default;

            /**
             * @brief Get the scaling value
             *
             * @return float The scaling value
             */
            auto getValue(void) const -> float;

            /**
             * @brief Set the scaling value
             *
             * @param value The new scaling value
             */
            auto setValue(float value) -> void;

        private:
            /**
             * @brief Layering value
             */
            float _value;
    };
}
