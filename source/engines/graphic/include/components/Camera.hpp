/*
** EPITECH PROJECT, 2025
** R-Type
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
             * @brief Copy constructor
             *
             * @param other the Camera to copy
             */
            Camera(const Camera &camera) = default;

            /**
             * @brief Move constructor
             *
             * @param other the Camera to move
             */
            Camera(Camera &&camera) noexcept;

            /**
             * @brief Destroy the Camera object
             */
            ~Camera() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param camera the Camera to copy
             * @return Reference to the assigned Camera object
             */
            auto operator=(const Camera &camera) -> Camera &;

            /**
             * @brief Move assignment operator
             *
             * @param camera the Camera to move
             * @return Reference to the assigned Camera object
             */
            auto operator=(Camera &&camera) noexcept -> Camera &;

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
