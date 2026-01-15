/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** MenuID
*/

#include "components/MenuID.hpp"

namespace graphic::components
{
    MenuID::MenuID(uint32_t id) :
        _id(id)
    {
    }

    MenuID::MenuID(MenuID &&other)
    {
        if (this != &other) {
            this->_id = other._id;

            other._id = 0;
        }
    }

    auto MenuID::operator=(MenuID &&other) -> MenuID &
    {
        if (this != &other) {
            this->_id = other._id;

            other._id = 0;
        }
        return *this;
    }

    auto MenuID::getID(void) -> uint32_t
    {
        return this->_id;
    }
}
