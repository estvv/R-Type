/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibTextureFactory
*/

#pragma once

#include "interfaces/renderer/textures/ITextureFactory.hpp"
#include "renderer/raylib/textures/RaylibTexture.hpp"

namespace renderer::raylib::textures
{
    class RaylibTextureFactory : public virtual renderer::textures::ITextureFactory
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
            auto createTexture(const renderer::Asset &asset) -> std::shared_ptr<renderer::textures::ITexture> override;
    };
};
