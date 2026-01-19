/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityBuilder
*/

#pragma once

#include "managers/EntityBuilder.hpp"

namespace engine::managers
{
    template <typename Component, typename... Args>
    auto EntityBuilder::with(Args &&...args) -> EntityBuilder &
    {
        this->_registry->emplaceComponent<Component>(this->_entity, std::forward<Args>(args)...);
        return *this;
    }
}
