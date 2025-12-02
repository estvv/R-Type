/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibTextureFactory
*/

#pragma once

#include "graphic/library/textures/ITextureFactory.hpp"
#include "graphic/raylib/textures/RaylibTexture.hpp"

namespace graphic::raylib::textures
{
    class RaylibTextureFactory : public virtual library::textures::ITextureFactory
    {
        public:
            /**
             * @brief Construct a new Raylib Texture Factory object
             */
            RaylibTextureFactory() = default;

            /**
             * @brief Create a Texture object
             *
             * @param asset The asset to create the texture from
             * @return The created texture
             */
            auto createTexture(const Asset &asset) -> std::shared_ptr<library::textures::ITexture> override;
    };
}
