/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Scroll
*/

#pragma once

namespace engine::components
{
    /**
     * @brief Represents a scrolling for game world
     */
    class Scroll
    {
        public:
            /**
             * @brief Construct a new Scroll component
             *
             * @param speed Scrolling speed
             * @param offset Scrolling offset
             * @param stopX Scrolling stop position
             */
            Scroll(float speed, float offset, float stopX = -1.0F);

            /**
             * @brief Copy constructor
             *
             * @param other The Scroll component to copy from
             */
            Scroll(const Scroll &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The Scroll component to move from
             */
            Scroll(Scroll &&other) noexcept;

            /**
             * @brief Destroy the Scroll component
             */
            ~Scroll() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param other The Scroll component to copy from
             * @return Reference to the assigned Scroll component
             */
            auto operator=(const Scroll &other) -> Scroll &;

            /**
             * @brief Move assignment operator
             *
             * @param other The Scroll component to move from
             * @return Reference to the assigned Scroll component
             */
            auto operator=(Scroll &&other) noexcept -> Scroll &;

            /**
             * @brief Get the scrolling speed
             *
             * @return The scrolling speed
             */
            auto getSpeed(void) const -> float;

            /**
             * @brief Get the scrolling offset
             *
             * @return The scrolling offset
             */
            auto getOffset(void) const -> float;

            /**
             * @brief Get the scrolling stop position
             *
             * @return The scrolling stop position
             */
            auto getStopX(void) const -> float;

            /**
             * @brief Set the scrolling speed
             *
             * @param speed The new scrolling speed
             */
            auto setSpeed(float speed) -> void;

            /**
             * @brief Set the scrolling offset
             *
             * @param offset The new scrolling offset
             */
            auto setOffset(float offset) -> void;

            /**
             * @brief Set the scrolling stop position
             *
             * @param stopX The new scrolling stop position
             */
            auto setStopX(float stopX) -> void;

            /**
             * @brief Update the scrolling offset based on speed and delta time
             *
             * @param deltaTime Time elapsed since last update
             */
            auto update(float deltaTime) -> void;

        private:
            /**
             * @brief Scrolling speed
             */
            float _speed;

            /**
             * @brief Scrolling offset
             */
            float _offset;

            /**
             * @brief Scrolling stop position
             */
            float _stopX;
    };
}
