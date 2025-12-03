/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibGraphic
*/

#pragma once

#include "graphic/library/IGraphic.hpp"
#include "graphic/library/textures/ITexture.hpp"
#include "graphic/raylib/audio/RaylibMusic.hpp"
#include "graphic/raylib/audio/RaylibSound.hpp"
#include "graphic/raylib/shapes/RaylibRectangle.hpp"
#include "graphic/raylib/textures/RaylibTexture.hpp"
#include "raylib.h"

namespace graphic::raylib
{
    class RaylibGraphic : public virtual library::IGraphic
    {
        public:
            /**
             * @brief Construct a new Raylib Graphic object
             */
            RaylibGraphic() = default;

            /**
             * @brief Destroy the Raylib Graphic object
             */
            ~RaylibGraphic() override;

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
            [[nodiscard]] auto windowIsOpen(void) const -> bool override;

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
             * @brief Draw a texture on the window
             *
             * @param tex Texture to draw
             * @param x texture position x
             * @param y texture position y
             * @param w texture width
             * @param h texture height
             */
            auto drawTexture(graphic::library::textures::ITexture &tex, int x, int y, int w, int h) -> void override;

            /**
             * @brief Clear the window background with a color
             *
             * @param color Color to use
             */
            auto clearBackground(int color) -> void override;

            /**
             * @brief Begin the drawing process
             */
            auto beginDrawing(void) -> void override;

            /**
             * @brief End the drawing process
             */
            auto endDrawing(void) -> void override;
    };
}
