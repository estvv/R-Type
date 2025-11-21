/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibWrapper
*/

#pragma once

#include "renderer/raylib/RaylibAudio.hpp"
#include "renderer/raylib/RaylibGraphic.hpp"
#include "renderer/raylib/RaylibInput.hpp"

namespace renderer::raylib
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
