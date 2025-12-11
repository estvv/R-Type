/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** NetworkID
*/

#include "components/NetworkID.hpp"

namespace game::components
{
    NetworkID::NetworkID(int id) :
        _id(id)
    {
    }

    auto NetworkID::getID(void) const -> int
    {
        return this->_id;
    }

    auto NetworkID::setID(int id) -> void
    {
        this->_id = id;
    }
}
