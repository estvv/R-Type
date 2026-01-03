/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Drop.cpp
*/

#include "components/Drop.hpp"

namespace rtype::components
{
    Drop::Drop(engine::ecs::Entity entity) :
        _entity(entity)
    {
    }

    Drop::Drop(const Drop &other) :
        _entity(other._entity)
    {
    }

    Drop::Drop(Drop &&other) noexcept :
        _entity(other._entity)
    {
        other._entity = engine::ecs::Entity(0);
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

            other._entity = engine::ecs::Entity(0);
        }

        return *this;
    }

    auto Drop::getEntity(void) const -> engine::ecs::Entity
    {
        return this->_entity;
    }

    auto Drop::setEntity(engine::ecs::Entity entity) -> void
    {
        this->_entity = entity;
    }
}
