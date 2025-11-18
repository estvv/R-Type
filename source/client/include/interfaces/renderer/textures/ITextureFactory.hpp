/*
** EPITECH PROJECT, 2025
** r-type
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
            virtual ~ITextureFactory() = default;
            virtual std::shared_ptr<renderer::textures::ITexture> createTexture(const renderer::Asset &asset) = 0;
    };
};
