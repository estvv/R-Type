/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ISystem
*/

#pragma once

#include "ecs/Registry.hpp"

namespace system
{
    class ISystem
    {
        public:
            virtual ~ISystem() = default;

            virtual void update(ecs::Registry &registry, float deltaTime) = 0;
    };
}
