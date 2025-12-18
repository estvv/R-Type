/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Camera
*/

#pragma once

#include "math/Vector2D.hpp"

namespace graphic::components
{
    class Camera
    {
        public:
            /**
             * @brief Construct a new Camera object
             *
             * @param zoom The zoom level (1.0f is default)
             * @param offsetX The x offset (usually screenWidth / 2)
             * @param offsetY The y offset (usually screenHeight / 2)
             * @param rotation The rotation in degrees
             */
            Camera(float zoom, const engine::math::Vector2D<float> &offset, float rotation = 0.0F);

            /**
             * @brief Construct a new Camera object
             *
             * @param zoom The zoom level (1.0f is default)
             * @param offsetX The x offset (usually screenWidth / 2)
             * @param offsetY The y offset (usually screenHeight / 2)
             * @param rotation The rotation in degrees
             */
            Camera(float zoom, float offsetX, float offsetY, float rotation = 0.0F);

            /**
             * @brief Destroy the Camera object
             */
            ~Camera() = default;

            /**
             * @brief Construct a new Camera object
             *
             * @param other The Camera to copy
             */
            Camera(const Camera &other) = default;

            /**
             * @brief Construct a new Camera object
             *
             * @param other The Camera to move
             */
            Camera(Camera &&other) noexcept = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Camera to copy
             * @return The updated Camera
             */
            auto operator=(const Camera &other) -> Camera & = default;

            /**
             * @brief Assignment operator
             *
             * @param other The Camera to move
             * @return The updated Camera
             */
            auto operator=(Camera &&other) noexcept -> Camera & = default;

            /**
             * @brief Get the Zoom object
             *
             * @return zoom level
             */
            auto getZoom(void) const -> float;

            /**
             * @brief Get the Offset object
             *
             * @return offset vector
             */
            auto getOffset(void) const -> engine::math::Vector2D<float>;

            /**
             * @brief Get the Rotation object
             *
             * @return rotation in degrees
             */
            auto getRotation(void) const -> float;

            /**
             * @brief Set the Zoom object
             *
             * @param zoom new zoom level
             */
            auto setZoom(float zoom) -> void;

            /**
             * @brief Set the Offset object
             *
             * @param offset new offset vector
             */
            auto setOffset(const engine::math::Vector2D<float> &offset) -> void;

            /**
             * @brief Set the Rotation object
             *
             * @param rotation new rotation in degrees
             */
            auto setRotation(float rotation) -> void;

        private:
            /**
             * @brief The zoom level
             */
            float _zoom;

            /**
             * @brief The offset vector
             */
            engine::math::Vector2D<float> _offset;

            /**
             * @brief The rotation in degrees
             */
            float _rotation;
    };
}
