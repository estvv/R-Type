/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityBuilder
*/

#include "managers/builders/EntityBuilder.hpp"

namespace managers::builders
{
    EntityBuilder::EntityBuilder(ecs::Registry &r, ecs::Entity e) :
        _registry(&r), _entity(e)
    {
    }

    auto EntityBuilder::getEntity(void) const -> ecs::Entity
    {
        return this->_entity;
    }

    auto EntityBuilder::build(void) -> ecs::Entity
    {
        return this->_entity;
    }
}
