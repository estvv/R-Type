/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EntityBuilder
*/

#include "managers/builders/EntityBuilder.hpp"

template <typename Component, typename... Args>
auto managers::builders::EntityBuilder::with(Args &&...args) -> EntityBuilder &
{
    this->_registry->emplaceComponent<Component>(this->_entity, std::forward<Args>(args)...);
    return *this;
}
