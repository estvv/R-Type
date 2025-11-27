/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityBuilder
*/

#pragma once

#include "ecs/Registry.hpp"

namespace managers::builders
{
    class EntityBuilder
    {
        public:
            EntityBuilder(ecs::Registry &r, ecs::Entity e);

            ~EntityBuilder() = default;

            auto getEntity(void) const -> ecs::Entity;

            template <typename Component, typename... Args>
            auto with(Args &&...args) -> EntityBuilder &;

            auto build(void) -> ecs::Entity;

        private:
            ecs::Registry &_registry;
            ecs::Entity    _entity;
    };
}

#include "EntityBuilder.tpp"
