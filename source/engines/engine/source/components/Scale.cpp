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

    Scale::Scale(const Scale &other) :
        _factor(other._factor)
    {
    }

    Scale::Scale(Scale &&other) noexcept :
        _factor(other._factor)
    {
    }

    auto Scale::operator=(const Scale &other) -> Scale &
    {
        if (this != &other) {
            this->_factor = other._factor;
        }
        return *this;
    }

    auto Scale::operator=(Scale &&other) noexcept -> Scale &
    {
        if (this != &other) {
            this->_factor = other._factor;
        }
        return *this;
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
