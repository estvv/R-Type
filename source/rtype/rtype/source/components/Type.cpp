/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Type
*/

#include "components/Type.hpp"

namespace rtype::components
{
    Type::Type(uint8_t id) :
        _id(id)
    {
    }

    Type::Type(const Type &other) :
        _id(other._id)
    {
    }

    Type::Type(Type &&other) noexcept :
        _id(other._id)
    {
        other._id = 0;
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

            other._id = 0;
        }
        return *this;
    }

    auto Type::getType(void) const -> uint8_t
    {
        return this->_id;
    }

    auto Type::setType(uint8_t id) -> void
    {
        this->_id = id;
    }
}
