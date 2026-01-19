/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityBuilder
*/

#include "managers/EntityBuilder.hpp"

namespace engine::managers
{
    EntityBuilder::EntityBuilder(engine::ecs::Registry &r, engine::ecs::Entity e) :
        _registry(&r), _entity(e)
    {
    }

    auto EntityBuilder::getEntity(void) const -> engine::ecs::Entity
    {
        return this->_entity;
    }

    auto EntityBuilder::build(void) -> engine::ecs::Entity
    {
        return this->_entity;
    }
}
