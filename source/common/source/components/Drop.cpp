/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Drop.cpp
*/

#include "components/Drop.hpp"

namespace components
{
    Drop::Drop(ecs::Entity entity) :
        _entity(entity)
    {
    }

    auto Drop::operator=(const Drop &other) -> Drop &
    {
        if (this != &other) {
            this->_entity = other._entity;
        }

        return *this;
    }

    auto Drop::operator=(Drop &&other) noexcept -> Drop &
    {
        if (this != &other) {
            this->_entity = other._entity;
        }

        return *this;
    }

    auto Drop::operator==(const Drop &other) const noexcept -> bool
    {
        return this->_entity == other._entity;
    }

    auto Drop::operator!=(const Drop &other) const noexcept -> bool
    {
        return !(*this == other);
    }

    auto Drop::getEntity() const noexcept -> ecs::Entity
    {
        return this->_entity;
    }

    auto Drop::setEntity(ecs::Entity entity) -> void
    {
        this->_entity = entity;
    }
}
