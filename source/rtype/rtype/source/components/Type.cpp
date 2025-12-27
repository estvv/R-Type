/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Type
*/

#include "components/Type.hpp"

namespace rtype::components
{
    Type::Type(int id) :
        _id(id)
    {
    }

    auto Type::operator=(const Type &other) -> Type &
    {
        if (this != &other) {
            this->_id = other._id;
        }
        return *this;
    }

    auto Type::operator=(Type &&other) noexcept -> Type &
    {
        if (this != &other) {
            this->_id = other._id;
        }
        return *this;
    }

    auto Type::getType(void) const -> int
    {
        return this->_id;
    }

    auto Type::setType(int id) -> void
    {
        this->_id = id;
    }
}
