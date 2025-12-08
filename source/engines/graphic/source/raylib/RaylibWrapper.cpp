/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibWrapper
*/

#include "raylib/RaylibWrapper.hpp"

namespace graphic::raylib
{
    auto RaylibWrapper::init(int width, int height, const std::string &title, int fps) -> void
    {
        this->initWindow(width, height, title.c_str());
        this->setFPS(fps);
        this->initAudioDevice();
    }
}
