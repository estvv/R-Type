#include "utils/config/JsonObjectIterator.hpp"

// Constructors
utils::config::JsonObjectIterator::JsonObjectIterator(nlohmann::json::const_iterator it)
{
    this->_it = it;
}

// Operators
bool utils::config::JsonObjectIterator::operator==(const JsonObjectIterator &other) const
{
    return this->_it == other._it;
}

bool utils::config::JsonObjectIterator::operator!=(const JsonObjectIterator &other) const
{
    return this->_it != other._it;
}

void utils::config::JsonObjectIterator::operator++(void)
{
    this->_it++;
}

std::pair<std::string, utils::config::JsonObject> utils::config::JsonObjectIterator::operator*(void) const
{
    return {this->_it.key(), JsonObject(this->_it.value())};
}
