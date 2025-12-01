/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ITextureFactory
*/

#pragma once

#include <memory>
#include <string>
#include "interfaces/renderer/textures/ITexture.hpp"
#include "renderer/Asset.hpp"

namespace renderer::textures
{
    class ITextureFactory
    {
        public:
            /**
             * @brief Destroy the ITextureFactory object
             */
            virtual ~ITextureFactory() = default;

            /**
             * @brief Create a Texture object
             *
             * @param asset The asset to create the texture from
             * @return The created texture
             */
            virtual auto createTexture(const renderer::Asset &asset) -> std::shared_ptr<renderer::textures::ITexture> = 0;
    };
}
