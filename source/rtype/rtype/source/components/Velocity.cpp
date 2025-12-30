/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Velocity
*/

#include "components/Velocity.hpp"

namespace rtype::components
{
    Velocity::Velocity(int8_t vx, int8_t vy) :
        _vx(vx), _vy(vy), _dx(0.F), _dy(0.F)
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

    auto Velocity::getVx(void) const -> int8_t
    {
        return this->_vx;
    }

    auto Velocity::getVy(void) const -> int8_t
    {
        return this->_vy;
    }

    auto Velocity::getDx(void) const -> int8_t
    {
        return this->_dx;
    }

    auto Velocity::getDy(void) const -> int8_t
    {
        return this->_dy;
    }

    auto Velocity::setVx(int8_t vx) -> void
    {
        this->_vx = vx;
    }

    auto Velocity::setVy(int8_t vy) -> void
    {
        this->_vy = vy;
    }

    auto Velocity::setDx(int8_t dx) -> void
    {
        this->_dx = dx;
    }

    auto Velocity::setDy(int8_t dy) -> void
    {
        this->_dy = dy;
    }
}
