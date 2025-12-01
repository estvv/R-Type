/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibGraphic
*/

#include "graphic/raylib/RaylibGraphic.hpp"
#include <iostream>

namespace graphic::raylib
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

    auto RaylibGraphic::initWindow(int width, int height, const char *title) -> void
    {
        SetTraceLogLevel(LOG_WARNING);
        InitWindow(width, height, title);
    }

    auto RaylibGraphic::resizeWindow(int width, int height) -> void
    {
        SetWindowSize(width, height);
    }

    auto RaylibGraphic::setFPS(int fps) -> void
    {
        SetTargetFPS(fps);
    }

    auto RaylibGraphic::windowIsOpen(void) const -> bool
    {
        return !WindowShouldClose();
    }

    auto RaylibGraphic::closeWindow(void) -> void
    {
        CloseWindow();
    }

    auto RaylibGraphic::createRectangle(float x, float y, float w, float h) -> std::unique_ptr<graphic::library::shapes::IRectangle>
    {
        return std::make_unique<graphic::raylib::shapes::RaylibRectangle>(x, y, w, h);
    }

    auto RaylibGraphic::drawTexture(graphic::library::textures::ITexture &texture, int x, int y, int w, int h) -> void
    {
        texture.draw(x, y, w, h);
    }

    auto RaylibGraphic::clearBackground([[maybe_unused]] int color) -> void
    {
        ClearBackground(WHITE);
    }

    auto RaylibGraphic::beginDrawing(void) -> void
    {
        BeginDrawing();
    }

    auto RaylibGraphic::endDrawing(void) -> void
    {
        EndDrawing();
    }
}
