/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibWrapper
*/

#pragma once

#include "raylib/RaylibRender.hpp"
#include "raylib/RaylibAudio.hpp"
#include "raylib/RaylibInput.hpp"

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
    };
}
