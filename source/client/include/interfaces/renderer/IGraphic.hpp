/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IGraphic
*/

#pragma once

#include <iostream>
#include <memory>
#include "interfaces/renderer/audio/IMusic.hpp"
#include "interfaces/renderer/audio/ISound.hpp"
#include "interfaces/renderer/shapes/IRectangle.hpp"
#include "interfaces/renderer/textures/ITexture.hpp"

namespace renderer
{
    class IGraphic
    {
        public:
            /**
             * @brief Destroy the IGraphic object
             */
            virtual ~IGraphic() = default;

            /**
             * @brief Init the window
             *
             * @param width width value of the window
             * @param height height value of the window
             * @param title title of the window
             */
            virtual auto initWindow(int width, int height, const char *title) -> void = 0;

            virtual auto resizeWindow(int width, int height) -> void = 0;

            /**
             * @brief Check if the window is open
             *
             * @return true if the window is open
             * @return false if the window is closed
             */
            [[nodiscard]] virtual auto windowIsOpen(void) const -> bool = 0;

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
             * @brief Draw a texture on the window
             *
             * @param tex Texture to draw
             * @param x texture position x
             * @param y texture position y
             * @param w texture width
             * @param h texture height
             */
            virtual auto drawTexture(textures::ITexture &tex, int x, int y, int w, int h) -> void = 0;

            /**
             * @brief Clear the window background with a color
             *
             * @param color Color to use
             */
            virtual auto clearBackground(int color) -> void = 0;

            /**
             * @brief Begin the drawing process
             */
            virtual auto beginDrawing(void) -> void = 0;

            /**
             * @brief End the drawing process
             */
            virtual auto endDrawing(void) -> void = 0;
    };
}
