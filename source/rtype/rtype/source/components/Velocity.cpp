/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Velocity
*/

#include "components/Velocity.hpp"

namespace rtype::components
{
    Velocity::Velocity(float vx, float vy) :
        _vx(vx), _vy(vy)
    {
    }

    auto Velocity::operator=(const Velocity &other) -> Velocity &
    {
        if (this != &other) {
            this->_vx = other._vx;
            this->_vy = other._vy;
        }
        return *this;
    }

    auto Velocity::operator=(Velocity &&other) noexcept -> Velocity &
    {
        if (this != &other) {
            this->_vx = other._vx;
            this->_vy = other._vy;
        }
        return *this;
    }

    auto Velocity::operator==(const Velocity &other) const -> bool
    {
        return this->_vx == other._vx && this->_vy == other._vy;
    }

    auto Velocity::operator!=(const Velocity &other) const -> bool
    {
        return !(*this == other);
    }

    auto Velocity::getVx(void) const -> float
    {
        return this->_vx;
    }

    auto Velocity::getVy(void) const -> float
    {
        return this->_vy;
    }

    auto Velocity::setVx(float vx) -> void
    {
        this->_vx = vx;
    }

    auto Velocity::setVy(float vy) -> void
    {
        this->_vy = vy;
    }
}
