/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** JsonObjectIterator
*/

#include "config/JsonObjectIterator.hpp"

namespace config
{
    JsonObjectIterator::JsonObjectIterator(const nlohmann::json::const_iterator &it) :
        _it(it)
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

    auto JsonObjectIterator::operator*(void) const -> std::pair<std::string, JsonObject>
    {
        return {this->_it.key(), JsonObject(this->_it.value())};
    }
}
