/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Entity
*/

#include "ecs/Entity.hpp"

namespace engine::ecs
{
    Entity::Entity(std::size_t id) :
        _id(id)
    {
    }

    Entity::operator std::size_t(void) const noexcept
    {
        return this->_id;
    }

    auto Entity::operator==(const Entity &o) const noexcept -> bool
    {
        return this->_id == o._id;
    }

    auto Entity::getID(void) const noexcept -> std::size_t
    {
        return this->_id;
    }
}
