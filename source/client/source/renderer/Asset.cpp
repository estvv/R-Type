/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Asset
*/

#include "renderer/Asset.hpp"

namespace renderer
{
    Asset::Asset(const std::string &key, const std::string &filepath) :
        _key(key), _filepath(filepath)
    {
    }

    auto Asset::getKey(void) const -> const std::string &
    {
        return this->_key;
    }

    auto Asset::getFilepath(void) const -> const std::string &
    {
        return this->_filepath;
    }

    auto Asset::setKey(const std::string &key) -> void
    {
        this->_key = key;
    }

    auto Asset::setFilepath(const std::string &filepath) -> void
    {
        this->_filepath = filepath;
    }
}
