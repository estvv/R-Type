/*
** EPITECH PROJECT, 2026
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

    auto RaylibRender::drawTexture(const std::string &key, int srcX, int srcY, int srcW, int srcH, int destX, int destY, int destW, int destH, float rotation) -> void
    {
        if (this->_textures.find(key) != this->_textures.end()) {
            this->_textures[key]->draw(srcX, srcY, srcW, srcH, destX, destY, destW, destH, rotation);
        } else {
            engine::logger::Logger::warn("Texture with key '" + key + "' not found.");
        }
    }

    auto RaylibRender::drawText(const std::string &text, int x, int y, float fontSize, engine::math::ColorRGBA color, engine::math::ColorRGBA bgColor) -> void
    {
        Color raylibColor = {static_cast<unsigned char>(color.getR()), static_cast<unsigned char>(color.getG()), static_cast<unsigned char>(color.getB()), static_cast<unsigned char>(color.getA())};
        Vector2 pos = {static_cast<float>(x), static_cast<float>(y)};

        if (bgColor.getA() > 0) {
            Color raylibBgColor = {static_cast<unsigned char>(bgColor.getR()), static_cast<unsigned char>(bgColor.getG()), static_cast<unsigned char>(bgColor.getB()),
                                   static_cast<unsigned char>(bgColor.getA())};
            Vector2 textSize = MeasureTextEx(GetFontDefault(), text.c_str(), fontSize, 1.0F);
            int padding = 4;

            DrawRectangle(x - padding, y - padding, (int)textSize.x + (padding * 2), (int)textSize.y + (padding * 2), raylibBgColor);
        }

        DrawTextEx(GetFontDefault(), text.c_str(), pos, fontSize, 2.0F, raylibColor);
    }

    auto RaylibRender::drawRectangle(float x, float y, float w, float h, engine::math::ColorRGBA color) -> void
    {
        Color raylibColor = {static_cast<unsigned char>(color.getR()), static_cast<unsigned char>(color.getG()), static_cast<unsigned char>(color.getB()), static_cast<unsigned char>(color.getA())};

        DrawRectangle(static_cast<int>(x), static_cast<int>(y), static_cast<int>(w), static_cast<int>(h), raylibColor);
    }

    auto RaylibRender::drawRectangleLines(float x, float y, float w, float h, float thickness, engine::math::ColorRGBA color) -> void
    {
        Color raylibColor = {static_cast<unsigned char>(color.getR()), static_cast<unsigned char>(color.getG()), static_cast<unsigned char>(color.getB()), static_cast<unsigned char>(color.getA())};

        DrawRectangleLinesEx({x, y, w, h}, thickness, raylibColor);
    }

    auto RaylibRender::getTextSize(const std::string &text, float fontSize) -> engine::math::Vector2D<float>
    {
        Vector2 size = MeasureTextEx(GetFontDefault(), text.c_str(), fontSize, 2.0F);

        return {size.x, size.y};
    }

    auto RaylibRender::clearBackground(engine::math::ColorRGBA color) -> void
    {
        Color raylibColor = {static_cast<unsigned char>(color.getR()), static_cast<unsigned char>(color.getG()), static_cast<unsigned char>(color.getB()), static_cast<unsigned char>(color.getA())};

        ClearBackground(raylibColor);
    }

    auto RaylibRender::beginDrawing(void) -> void
    {
        BeginDrawing();
    }

    auto RaylibRender::endDrawing(void) -> void
    {
        EndDrawing();
    }

    auto RaylibRender::beginMode2D(const engine::math::Point2D<float> &target, const engine::math::Vector2D<float> &offset, float rotation, float zoom) -> void
    {
        Camera2D camera = {
            .offset = Vector2{offset.getX(), offset.getY()},
            .target = Vector2{target.getX(), target.getY()},
            .rotation = rotation,
            .zoom = zoom,
        };

        BeginMode2D(camera);
    }

    auto RaylibRender::endMode2D(void) -> void
    {
        EndMode2D();
    }

    auto RaylibRender::getFrameTime(void) const -> float
    {
        return GetFrameTime();
    }
}
