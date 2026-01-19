/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Velocity
*/

#include "components/Velocity.hpp"

namespace game::components
{
    Velocity::Velocity(int16_t vx, int16_t vy) :
        _v(vx, vy)
    {
    }

    Velocity::Velocity(engine::math::Vector2D<int16_t> v) :
        _v(v)
    {
    }

    Velocity::Velocity(Velocity &&other) noexcept :
        _v(std::move(other._v))
    {
    }

    auto Velocity::operator=(const Velocity &other) -> Velocity &
    {
        if (this != &other) {
            this->_v = other._v;
        }
        return *this;
    }

    auto Velocity::operator=(Velocity &&other) noexcept -> Velocity &
    {
        if (this != &other) {
            this->_v = std::move(other._v);

            other._v = engine::math::Vector2D<int16_t>(0, 0);
        }
        return *this;
    }

    auto Velocity::getVx(void) const -> int16_t
    {
        return this->_v.getX();
    }

    auto Velocity::getVy(void) const -> int16_t
    {
        return this->_v.getY();
    }

    auto Velocity::getV(void) const -> engine::math::Vector2D<int16_t>
    {
        return this->_v;
    }

    auto Velocity::setVx(int16_t vx) -> void
    {
        this->_v.setX(vx);
    }

    auto Velocity::setVy(int16_t vy) -> void
    {
        this->_v.setY(vy);
    }

    auto Velocity::setV(const engine::math::Vector2D<int16_t> &v) -> void
    {
        this->_v = v;
    }
}
