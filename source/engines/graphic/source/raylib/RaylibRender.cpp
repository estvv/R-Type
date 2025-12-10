/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibRender
*/

#include "raylib/RaylibRender.hpp"

namespace graphic::raylib
{
    auto RaylibRender::initWindow(int width, int height, const char *title) -> void
    {
        SetTraceLogLevel(LOG_WARNING);
        InitWindow(width, height, title);

        SetExitKey(0); // Disable default exit key (ESC)
    }

    auto RaylibRender::resizeWindow(int width, int height) -> void
    {
        SetWindowSize(width, height);
    }

    auto RaylibRender::setFPS(int fps) -> void
    {
        SetTargetFPS(fps);
    }

    auto RaylibRender::windowIsOpen(void) const -> bool
    {
        return !WindowShouldClose();
    }

    auto RaylibRender::closeWindow(void) -> void
    {
        this->_textures.clear();
        CloseWindow();
    }

    auto RaylibRender::createRectangle(float x, float y, float w, float h) -> std::unique_ptr<graphic::library::shapes::IRectangle>
    {
        return std::make_unique<shapes::RaylibRectangle>(x, y, w, h);
    }

    auto RaylibRender::loadTexture(const std::string &key, const std::string &path) -> void
    {
        if (this->_textures.find(key) == this->_textures.end()) {
            this->_textures[key] = std::make_shared<textures::RaylibTexture>(path);
        }
    }

    auto RaylibRender::drawTexture(const std::string &key, int x, int y, int w, int h) -> void
    {
        if (this->_textures.find(key) != this->_textures.end()) {
            this->_textures[key]->draw(x, y, w, h);
        } else {
            engine::logger::Logger::warn("Texture with key '" + key + "' not found.");
        }
    }

    auto RaylibRender::clearBackground([[maybe_unused]] int color) -> void
    {
        ClearBackground(WHITE);
    }

    auto RaylibRender::beginDrawing(void) -> void
    {
        BeginDrawing();
    }

    auto RaylibRender::endDrawing(void) -> void
    {
        EndDrawing();
    }

    auto RaylibRender::beginMode2D(const engine::math::Point2D &target, const engine::math::Vector2D &offset, float rotation, float zoom) -> void
    {
        Camera2D camera;

        camera.target = (Vector2){(float)target.getX(), (float)target.getY()};
        camera.offset = (Vector2){(float)offset.getX(), (float)offset.getY()};
        camera.rotation = rotation;
        camera.zoom = zoom;

        BeginMode2D(camera);
    }

    auto RaylibRender::endMode2D(void) -> void
    {
        EndMode2D();
    }
}
