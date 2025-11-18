/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ITexture
*/

#pragma once

namespace renderer::textures
{
    class ITexture
    {
        public:
            virtual ~ITexture() = default;
            virtual void draw(int x, int y, int w, int h) = 0;
    };
};
