/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** Rotation
*/

#include "components/Rotation.hpp"

namespace graphic::components
{
    Rotation::Rotation(float angle) :
        _angle(angle)
    {
    }

    Rotation::Rotation(Rotation &&rotation) noexcept :
        _angle(rotation._angle)
    {
    }

    auto Rotation::operator=(const Rotation &rotation) -> Rotation &
    {
        if (this != &rotation) {
            this->_angle = rotation._angle;
        }
        return *this;
    }

    auto Rotation::operator=(Rotation &&rotation) noexcept -> Rotation &
    {
        if (this != &rotation) {
            this->_angle = rotation._angle;
        }
        return *this;
    }

    auto Rotation::getAngle(void) const -> float
    {
        return this->_angle;
    }

    auto Rotation::setAngle(float angle) -> void
    {
        this->_angle = angle;
    }
}
