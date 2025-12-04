/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** IEntityFactory
*/

#pragma once

#include "ecs/Registry.hpp"
#include "enums/EntityType.hpp"
#include "managers/EntityBuilder.hpp"

namespace game::managers
{
    class IEntityFactory
    {
        public:
            virtual ~IEntityFactory() = default;

            virtual auto create(engine::ecs::Registry &r, rtype::enums::EntityType type) -> game::managers::EntityBuilder = 0;
    };
}
