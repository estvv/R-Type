/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibGraphic
*/

#pragma once

#include "interfaces/renderer/IGraphic.hpp"
#include "interfaces/renderer/textures/ITexture.hpp"
#include "raylib.h"
#include "renderer/raylib/audio/RaylibMusic.hpp"
#include "renderer/raylib/audio/RaylibSound.hpp"
#include "renderer/raylib/shapes/RaylibRectangle.hpp"
#include "renderer/raylib/textures/RaylibTexture.hpp"

namespace renderer::raylib
{
    class RaylibGraphic : public IGraphic
    {
        public:
            RaylibGraphic() = default;
            ~RaylibGraphic() override;
            void initWindow(int width, int height, const char *title) override;
            void setFPS(int fps) override;
            bool windowIsOpen(void) const override;
            void closeWindow(void) override;
            std::unique_ptr<renderer::shapes::IRectangle> createRectangle(float x, float y, float w, float h) override;
            void drawTexture(renderer::textures::ITexture &tex, int x, int y, int w, int h);
            void clearBackground(int color) override;
            void beginDrawing(void) override;
            void endDrawing(void) override;
    };
};
