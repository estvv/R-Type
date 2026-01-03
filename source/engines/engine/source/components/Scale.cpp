/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Scale
*/

#include "components/Scale.hpp"

namespace engine::components
{
    Scale::Scale(float factor) :
        _factor(factor)
    {
    }

    auto Scale::operator*(float value) const -> float
    {
        return this->_factor * value;
    }

    auto Scale::getFactor(void) const -> float
    {
        return this->_factor;
    }

    auto Scale::setFactor(float factor) -> void
    {
        this->_factor = factor;
    }
}
