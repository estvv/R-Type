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
            Camera(float zoom, const engine::math::Vector2D &offset, float rotation = 0.0f);

            Camera(float zoom, float offsetX, float offsetY, float rotation = 0.0f);

            /**
             * @brief Destroy the Camera object
             */
            ~Camera() = default;
            Camera(const Camera &other) = default;
            Camera(Camera &&other) noexcept = default;
            auto operator=(const Camera &other) -> Camera & = default;
            auto operator=(Camera &&other) noexcept -> Camera & = default;

            auto getZoom(void) const -> float;
            auto getOffset(void) const -> engine::math::Vector2D;
            auto getRotation(void) const -> float;

            auto setZoom(float zoom) -> void;
            auto setOffset(const engine::math::Vector2D &offset) -> void;
            auto setRotation(float rotation) -> void;

        private:
            float _zoom;
            engine::math::Vector2D _offset;
            float _rotation;
    };
}
