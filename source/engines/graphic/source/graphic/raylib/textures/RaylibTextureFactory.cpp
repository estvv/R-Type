/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RaylibTextureFactory
*/

#include "graphic/raylib/textures/RaylibTextureFactory.hpp"

namespace graphic::raylib::textures
{
    auto RaylibTextureFactory::createTexture(const Asset &asset) -> std::shared_ptr<library::textures::ITexture>
    {
        return std::make_shared<RaylibTexture>(asset.getFilepath());
    }
}
