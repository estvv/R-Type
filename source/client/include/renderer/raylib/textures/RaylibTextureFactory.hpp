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
            // Constructors
            RaylibTextureFactory() = default;

            // Publics methods
            std::shared_ptr<renderer::textures::ITexture> createTexture(const renderer::Asset &asset)
            {
                return std::make_shared<renderer::raylib::textures::RaylibTexture>(asset.getFilepath());
            }
    };
};
