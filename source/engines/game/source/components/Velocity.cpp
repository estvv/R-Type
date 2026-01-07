/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Velocity
*/

#include "components/Velocity.hpp"

namespace game::components
{
    Velocity::Velocity(float vx, float vy) :
        _v(vx, vy)
    {
    }

    Velocity::Velocity(engine::math::Vector2D<float> v) :
        _v(v)
    {
    }

    Velocity::Velocity(Velocity &&other) noexcept :
        _v(std::move(other._v))
    {
        other._v = engine::math::Vector2D<float>();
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
            other._v = engine::math::Vector2D<float>();
        }
        return *this;
    }

    auto Velocity::getVx(void) const -> float
    {
        return this->_v.getX();
    }

    auto Velocity::getVy(void) const -> float
    {
        return this->_v.getY();
    }

    auto Velocity::getV(void) const -> engine::math::Vector2D<float>
    {
        return this->_v;
    }

    auto Velocity::setVx(float vx) -> void
    {
        this->_v.setX(vx);
    }

    auto Velocity::setVy(float vy) -> void
    {
        this->_v.setY(vy);
    }

    auto Velocity::setV(const engine::math::Vector2D<float> &v) -> void
    {
        this->_v = v;
    }
}
