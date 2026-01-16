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
             * @brief Copy constructor for Layer component
             *
             * @param other The Layer component to copy from
             */
            Layer(const Layer &other) = default;

            /**
             * @brief Move constructor for Layer component
             *
             * @param other The Layer component to move from
             */
            Layer(Layer &&other) noexcept;

            /**
             * @brief Destroy the Layer component
             */
            ~Layer() = default;

            /**
             * @brief Copy assignment operator for Layer component
             *
             * @param other The Layer component to copy from
             * @return Reference to the assigned Layer component
             */
            auto operator=(const Layer &other) -> Layer &;

            /**
             * @brief Move assignment operator for Layer component
             *
             * @param other The Layer component to move from
             * @return Reference to the assigned Layer component
             */
            auto operator=(Layer &&other) noexcept -> Layer &;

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
