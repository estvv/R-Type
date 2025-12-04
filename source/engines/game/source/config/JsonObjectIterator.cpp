/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** JsonObjectIterator
*/

#include "config/JsonObjectIterator.hpp"

namespace game::config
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

    auto JsonObjectIterator::operator*(void) const -> std::pair<std::string, game::config::JsonObject>
    {
        return {this->_it.key(), game::config::JsonObject(this->_it.value())};
    }
}
