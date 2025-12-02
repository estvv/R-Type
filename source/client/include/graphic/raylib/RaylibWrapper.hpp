/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibWrapper
*/

#pragma once

#include "graphic/raylib/RaylibAudio.hpp"
#include "graphic/raylib/RaylibGraphic.hpp"
#include "graphic/raylib/RaylibInput.hpp"

namespace graphic::raylib
{
    /**
     * @brief Wrapper class that combines RaylibGraphic, RaylibAudio, and RaylibInput
     */
    class RaylibWrapper : public RaylibGraphic, public RaylibAudio, public RaylibInput
    {
        public:
            /**
             * @brief Construct a new Raylib Wrapper object
             */
            RaylibWrapper() = default;
    };
}
