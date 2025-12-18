/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkID
*/

#include "components/NetworkID.hpp"

namespace game::components
{
    NetworkID::NetworkID(uint32_t id) :
        _id(id)
    {
    }

    auto NetworkID::getID(void) const -> uint32_t
    {
        return this->_id;
    }

    auto NetworkID::setID(uint32_t id) -> void
    {
        this->_id = id;
    }
}
