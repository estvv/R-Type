/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibTextureFactory
*/

#include "renderer/raylib/textures/RaylibTextureFactory.hpp"

namespace renderer::raylib::textures
{
    auto RaylibTextureFactory::createTexture(const renderer::Asset &asset) -> std::shared_ptr<renderer::textures::ITexture>
    {
        return std::make_shared<RaylibTexture>(asset.getFilepath());
    }
}
