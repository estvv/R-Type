/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** RaylibRender
*/

#pragma once

#include <iostream>
#include <unordered_map>
#include "library/IRender.hpp"
#include "library/textures/ITexture.hpp"
#include "logger/Logger.hpp"
#include "raylib.h"
#include "raylib/audio/RaylibMusic.hpp"
#include "raylib/audio/RaylibSound.hpp"
#include "raylib/shapes/RaylibRectangle.hpp"
#include "raylib/textures/RaylibTexture.hpp"

namespace graphic::raylib
{
    class RaylibRender : public virtual library::IRender
    {
        public:
            /**
             * @brief Construct a new Raylib Render object
             */
            RaylibRender() = default;

            /**
             * @brief Destroy the Raylib Graphic object
             */
            ~RaylibRender() override = default;

            /**
             * @brief Init the window
             *
             * @param width width value of the window
             * @param height height value of the window
             * @param title title of the window
             */
            auto initWindow(int width, int height, const char *title) -> void override;

            /**
             * @brief Resize the window
             *
             * @param width New width of the window
             * @param height New height of the window
             */
            auto resizeWindow(int width, int height) -> void override;

            /**
             * @brief Set the FPS value
             *
             * @param fps FPS value to set
             */
            auto setFPS(int fps) -> void override;

            /**
             * @brief Check if the window is open
             *
             * @return true if the window is open
             * @return false if the window is closed
             */
            auto windowIsOpen(void) const -> bool override;

            /**
             * @brief Close the window
             */
            auto closeWindow(void) -> void override;

            /**
             * @brief Create a Rectangle object
             *
             * @param x x position of the rectangle
             * @param y y position of the rectangle
             * @param w width of the rectangle
             * @param h height of the rectangle
             * @return the created Rectangle object
             */
            auto createRectangle(float x, float y, float w, float h) -> std::unique_ptr<graphic::library::shapes::IRectangle> override;

            /**
             * @brief Load a texture from file
             *
             * @param key Key to identify the texture
             * @param path Path to the texture file
             */
            auto loadTexture(const std::string &key, const std::string &path) -> void override;

            /**
             * @brief Draw a texture on the window
             *
             * @param tex Texture to draw
             * @param x texture position x
             * @param y texture position y
             * @param w texture width
             * @param h texture height
             */
            auto drawTexture(const std::string &key, int x, int y, int w, int h) -> void override;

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
            auto drawTexture(const std::string &key, int srcX, int srcY, int srcW, int srcH, int destX, int destY, int destW, int destH, float rotation) -> void override;

            /**
             * @brief Draw text on the window
             *
             * @param text Text to draw
             * @param x position x
             * @param y position y
             * @param fontSize Font size
             * @param color Color to use
             */
            auto drawText(const std::string &text, int x, int y, float fontSize, engine::math::ColorRGBA color, engine::math::ColorRGBA bgColor) -> void override;

            /**
             * @brief Draw a rectangle on the window
             *
             * @param x x position of the rectangle
             * @param y y position of the rectangle
             * @param w width of the rectangle
             * @param h height of the rectangle
             * @param color Color to use
             */
            auto drawRectangle(float x, float y, float w, float h, engine::math::ColorRGBA color) -> void override;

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
            auto drawRectangleLines(float x, float y, float w, float h, float thickness, engine::math::ColorRGBA color) -> void override;

            /**
             * @brief Get the size of a text
             *
             * @param text text to get size
             * @param fontSize font size of text
             * @return Vector2D with text size
             */
            auto getTextSize(const std::string &text, float fontSize) -> engine::math::Vector2D<float> override;

            /**
             * @brief Clear the window background with a color
             *
             * @param color Color to use
             */
            auto clearBackground(engine::math::ColorRGBA color) -> void override;

            /**
             * @brief Begin the drawing process
             */
            auto beginDrawing(void) -> void override;

            /**
             * @brief End the drawing process
             */
            auto endDrawing(void) -> void override;

            /**
             * @brief Begin 2D mode with a camera
             *
             * @param target Target point of the camera
             * @param offset Offset of the camera
             * @param rotation Rotation of the camera
             * @param zoom Zoom of the camera
             */
            auto beginMode2D(const engine::math::Point2D<float> &target, const engine::math::Vector2D<float> &offset, float rotation, float zoom) -> void override;

            /**
             * @brief End 2D mode
             */
            auto endMode2D(void) -> void override;

            /**
             * @brief Get the frame time (delta time)
             *
             * @return float Frame time in seconds
             */
            auto getFrameTime(void) const -> float override;

        private:
            /**
             * @brief Map of loaded textures
             */
            std::unordered_map<std::string, std::shared_ptr<graphic::library::textures::ITexture>> _textures;
    };
}
