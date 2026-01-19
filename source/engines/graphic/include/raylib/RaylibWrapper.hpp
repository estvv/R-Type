/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** RaylibWrapper
*/

#pragma once

#include "raylib/RaylibAudio.hpp"
#include "raylib/RaylibInput.hpp"
#include "raylib/RaylibRender.hpp"

namespace graphic::raylib
{
    /**
     * @brief Wrapper class that combines RaylibRender, RaylibAudio, and RaylibInput
     */
    class RaylibWrapper : public RaylibRender, public RaylibAudio, public RaylibInput
    {
        public:
            /**
             * @brief Construct a new Raylib Wrapper object
             */
            RaylibWrapper() = default;

            /**
             * @brief Initialize the Raylib wrapper with window and audio settings
             *
             * @param width Width of the window
             * @param height Height of the window
             * @param title Title of the window
             * @param fps Frames per second
             */
            auto init(int width, int height, const std::string &title, int fps) -> void;
    };
}
