/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Asset
*/

#include "renderer/Asset.hpp"

namespace renderer
{
    Asset::Asset(const std::string &key, const std::string &filepath) : _key(key), _filepath(filepath)
    {
    }

    // Getters
    const std::string &Asset::getKey(void) const
    {
        return this->_key;
    }

    const std::string &Asset::getFilepath(void) const
    {
        return this->_filepath;
    }

    // Setters
    void Asset::setKey(const std::string &key)
    {
        this->_key = key;
    }

    void Asset::setFilepath(const std::string &filepath)
    {
        this->_filepath = filepath;
    }
}
