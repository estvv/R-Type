/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** RaylibTextureFactory
*/

#include "renderer/raylib/textures/RaylibTextureFactory.hpp"

namespace renderer::raylib::textures
{
    std::shared_ptr<renderer::textures::ITexture> RaylibTextureFactory::createTexture(const renderer::Asset &asset)
    {
        return std::make_shared<RaylibTexture>(asset.getFilepath());
    }
}
