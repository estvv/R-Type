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

    NetworkID::NetworkID(const NetworkID &other) :
        _id(other._id)
    {
    }

    NetworkID::NetworkID(NetworkID &&other) noexcept :
        _id(other._id)
    {
        other._id = 0;
    }

    auto NetworkID::operator=(const NetworkID &other) -> NetworkID &
    {
        if (this != &other) {
            this->_id = other._id;
        }
        return *this;
    }

    auto NetworkID::operator=(NetworkID &&other) noexcept -> NetworkID &
    {
        if (this != &other) {
            this->_id = other._id;
            other._id = 0;
        }
        return *this;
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
