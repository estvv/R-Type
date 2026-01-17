/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IRender
*/

#pragma once

#include <iostream>
#include <memory>
#include "library/audio/IMusic.hpp"
#include "library/audio/ISound.hpp"
#include "library/shapes/IRectangle.hpp"
#include "library/textures/ITexture.hpp"
#include "math/Point2D.hpp"
#include "math/Vector2D.hpp"

namespace graphic::library
{
    class IRender
    {
        public:
            /**
             * @brief Destroy the IRender object
             */
            virtual ~IRender() = default;

            /**
             * @brief Init the window
             *
             * @param width width value of the window
             * @param height height value of the window
             * @param title title of the window
             */
            virtual auto initWindow(int width, int height, const char *title) -> void = 0;

            /**
             * @brief Resize the window
             *
             * @param width New width of the window
             * @param height New height of the window
             */
            virtual auto resizeWindow(int width, int height) -> void = 0;

            /**
             * @brief Check if the window is open
             *
             * @return true if the window is open
             * @return false if the window is closed
             */
            virtual auto windowIsOpen(void) const -> bool = 0;

            /**
             * @brief Close the window
             */
            virtual auto closeWindow(void) -> void = 0;

            /**
             * @brief Set the FPS value
             *
             * @param fps FPS value to set
             */
            virtual auto setFPS(int fps) -> void = 0;

            /**
             * @brief Create a Rectangle object
             *
             * @param x x position of the rectangle
             * @param y y position of the rectangle
             * @param w width of the rectangle
             * @param h height of the rectangle
             * @return the created Rectangle object
             */
            virtual auto createRectangle(float x, float y, float w, float h) -> std::unique_ptr<shapes::IRectangle> = 0;

            /**
             * @brief Load a texture from a file
             *
             * @param key Key to identify the texture
             * @param path Path to the texture file
             */
            virtual auto loadTexture(const std::string &key, const std::string &path) -> void = 0;

            /**
             * @brief Draw a texture on the window
             *
             * @param tex Texture to draw
             * @param x texture position x
             * @param y texture position y
             * @param w texture width
             * @param h texture height
             */
            virtual auto drawTexture(const std::string &key, int x, int y, int w, int h) -> void = 0;

            /**
             * @brief Draw a texture on the window with source and destination rectangles
             *
             * @param key Texture to draw
             * @param srcX Source rectangle x position
             * @param srcY Source rectangle y position
             * @param srcW Source rectangle width
             * @param srcH Source rectangle height
             * @param destX Destination rectangle x position
             * @param destY Destination rectangle y position
             * @param destW Destination rectangle width
             * @param destH Destination rectangle height
             */
            virtual auto drawTexture(const std::string &key, int srcX, int srcY, int srcW, int srcH, int destX, int destY, int destW, int destH, float rotation) -> void = 0;

            /**
             * @brief Draw text on the window
             *
             * @param text Text to draw
             * @param x position x
             * @param y position y
             * @param fontSize Font size
             * @param color Color to use
             */
            virtual auto drawText(const std::string &text, int x, int y, float fontSize, engine::math::ColorRGBA color, engine::math::ColorRGBA bgColor) -> void = 0;

            /**
             * @brief Draw a rectangle on the window
             *
             * @param x x position of the rectangle
             * @param y y position of the rectangle
             * @param w width of the rectangle
             * @param h height of the rectangle
             * @param color Color to use
             */
            virtual auto drawRectangle(float x, float y, float w, float h, engine::math::ColorRGBA color) -> void = 0;

            /**
             * @brief Draw a rectangle line on the window
             *
             * @param x x position of the rectangle
             * @param y y position of the rectangle
             * @param w width of the rectangle
             * @param h height of the rectangle
             * @param thickness thickness of the lines
             * @param color Color to use
             */
            virtual auto drawRectangleLines(float x, float y, float w, float h, float thickness, engine::math::ColorRGBA color) -> void = 0;

            /**
             * @brief Get the size of a text
             *
             * @param text text to get size
             * @param fontSize font size of text
             * @return Vector2D with text size
             */
            virtual auto getTextSize(const std::string &text, float fontSize) -> engine::math::Vector2D<float> = 0;

            /**
             * @brief Clear the window background with a color
             *
             * @param color Color to use
             */
            virtual auto clearBackground(engine::math::ColorRGBA color) -> void = 0;

            /**
             * @brief Begin the drawing process
             */
            virtual auto beginDrawing(void) -> void = 0;

            /**
             * @brief End the drawing process
             */
            virtual auto endDrawing(void) -> void = 0;

            /**
             * @brief Begin 2D mode with a camera
             *
             * @param target Target point of the camera
             * @param offset Offset of the camera
             * @param rotation Rotation of the camera
             * @param zoom Zoom of the camera
             */
            virtual auto beginMode2D(const engine::math::Point2D<float> &target, const engine::math::Vector2D<float> &offset, float rotation, float zoom) -> void = 0;

            /**
             * @brief End 2D mode
             */
            virtual auto endMode2D(void) -> void = 0;

            /**
             * @brief Get the frame time (delta time)
             *
             * @return float Frame time in seconds
             */
            virtual auto getFrameTime(void) const -> float = 0;
    };
}
