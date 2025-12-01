/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ITextureFactory
*/

#pragma once

#include <memory>
#include <string>
#include "graphic/Asset.hpp"
#include "graphic/library/textures/ITexture.hpp"

namespace graphic::library::textures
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
            virtual auto createTexture(const Asset &asset) -> std::shared_ptr<library::textures::ITexture> = 0;
    };
}
