/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** JsonObjectIterator
*/

#include "config/JsonObjectIterator.hpp"
#include "config/JsonObject.hpp"

namespace engine::config
{
    JsonObjectIterator::JsonObjectIterator(const nlohmann::json::const_iterator &it, const std::string &parentContext) :
        _it(it), _parentContext(parentContext)
    {
    }

    auto JsonObjectIterator::operator==(const JsonObjectIterator &other) const -> bool
    {
        return this->_it == other._it;
    }

    auto JsonObjectIterator::operator!=(const JsonObjectIterator &other) const -> bool
    {
        return this->_it != other._it;
    }

    auto JsonObjectIterator::operator++(void) -> void
    {
        this->_it++;
    }

    auto JsonObjectIterator::operator*(void) const -> std::pair<std::string, engine::config::JsonObject>
    {
        return {this->_it.key(), engine::config::JsonObject(this->_it.value())};
    }
}
