/*
** EPITECH PROJECT, 2025
** r-type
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
            virtual void initWindow(int width, int height, const char *title) = 0;

            /**
             * @brief Check if the window is open
             *
             * @return true if the window is open
             * @return false if the window is closed
             */
            virtual bool windowIsOpen(void) const = 0;

            /**
             * @brief Close the window
             */
            virtual void closeWindow(void) = 0;

            /**
             * @brief Set the FPS value
             *
             * @param fps FPS value to set
             */
            virtual void setFPS(int fps) = 0;

            /**
             * @brief Create a Rectangle object
             *
             * @param x x position of the rectangle
             * @param y y position of the rectangle
             * @param w width of the rectangle
             * @param h height of the rectangle
             * @return the created Rectangle object
             */
            virtual std::unique_ptr<shapes::IRectangle> createRectangle(float x, float y, float w, float h) = 0;

            // virtual std::unique_ptr<textures::ITexture> loadTexture(const std::string &path) = 0;
            // virtual std::unique_ptr<audio::IMusic> loadMusic(const std::string &file) = 0;
            // virtual std::unique_ptr<audio::ISound> loadSound(const std::string &file) = 0;

            /**
             * @brief Draw a texture on the window
             *
             * @param tex Texture to draw
             * @param x texture position x
             * @param y texture position y
             * @param w texture width
             * @param h texture height
             */
            virtual void drawTexture(textures::ITexture &tex, int x, int y, int w, int h) = 0;

            /**
             * @brief Clear the window background with a color
             *
             * @param color Color to use
             */
            virtual void clearBackground(int color) = 0;

            /**
             * @brief Begin the drawing process
             */
            virtual void beginDrawing(void) = 0;

            /**
             * @brief End the drawing process
             */
            virtual void endDrawing(void) = 0;
    };
};
