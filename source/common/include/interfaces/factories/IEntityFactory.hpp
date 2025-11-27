/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IEntityFactory
*/

#pragma once

#include "ecs/Registry.hpp"
#include "enums/EntityType.hpp"
#include "managers/builders/EntityBuilder.hpp"

namespace interfaces::factories
{
    class IEntityFactory
    {
        public:
            virtual ~IEntityFactory() = default;

            virtual auto create(ecs::Registry &r, enums::EntityType type) -> managers::builders::EntityBuilder = 0;
    };
}
