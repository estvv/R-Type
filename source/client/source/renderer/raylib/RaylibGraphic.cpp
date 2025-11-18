/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibGraphic
*/

#include "renderer/raylib/RaylibGraphic.hpp"
#include <iostream>

namespace renderer::raylib
{
    RaylibGraphic::~RaylibGraphic()
    {
        if (IsAudioDeviceReady()) {
            CloseAudioDevice();
        }
        if (!WindowShouldClose()) {
            CloseWindow();
        }
    }

    void RaylibGraphic::initWindow(int width, int height, const char *title)
    {
        SetTraceLogLevel(LOG_WARNING);
        InitWindow(width, height, title);
    }

    void RaylibGraphic::setFPS(int fps)
    {
        SetTargetFPS(fps);
    }

    bool RaylibGraphic::windowIsOpen(void) const
    {
        return !WindowShouldClose();
    }

    void RaylibGraphic::closeWindow(void)
    {
        CloseWindow();
    }

    std::unique_ptr<renderer::shapes::IRectangle> RaylibGraphic::createRectangle(float x, float y, float w, float h)
    {
        return std::make_unique<shapes::RaylibRectangle>(x, y, w, h);
    }

    void RaylibGraphic::drawTexture(renderer::textures::ITexture &texture, int x, int y, int w, int h)
    {
        texture.draw(x, y, w, h);
    }

    void RaylibGraphic::clearBackground(int color)
    {
        ClearBackground(WHITE);
    }

    void RaylibGraphic::beginDrawing()
    {
        BeginDrawing();
    }

    void RaylibGraphic::endDrawing()
    {
        EndDrawing();
    }
}
