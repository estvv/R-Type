/*
** EPITECH PROJECT, 2026
** mirror
** File description:
** Parallax
*/

#include "components/Parallax.hpp"

namespace graphic::components
{
    Parallax::Parallax(float x, float y, int limitX, int limitY) :
        _velocity(x, y), _current(0.0F, 0.0F), _limit(limitX, limitY)
    {
    }

    Parallax::Parallax(Parallax &&parallax) noexcept :
        _velocity(parallax._velocity), _current(parallax._current), _limit(parallax._limit)
    {
    }

    auto Parallax::operator=(const Parallax &parallax) -> Parallax &
    {
        if (this != &parallax) {
            this->_velocity = parallax._velocity;
            this->_current = parallax._current;
            this->_limit = parallax._limit;
        }
        return *this;
    }

    auto Parallax::operator=(Parallax &&parallax) noexcept -> Parallax &
    {
        if (this != &parallax) {
            this->_velocity = parallax._velocity;
            this->_current = parallax._current;
            this->_limit = parallax._limit;
        }
        return *this;
    }

    auto Parallax::getVelocity(void) const -> engine::math::Vector2D<float>
    {
        return this->_velocity;
    }

    auto Parallax::getCurrent(void) const -> engine::math::Vector2D<float>
    {
        return this->_current;
    }

    auto Parallax::getLimit(void) const -> engine::math::Vector2D<int>
    {
        return this->_limit;
    }

    auto Parallax::setVelocity(const engine::math::Vector2D<float> &velocity) -> void
    {
        this->_velocity = velocity;
    }

    auto Parallax::setCurrent(const engine::math::Vector2D<float> &current) -> void
    {
        this->_current = current;
    }

    auto Parallax::setLimit(const engine::math::Vector2D<int> &limit) -> void
    {
        this->_limit = limit;
    }
}
