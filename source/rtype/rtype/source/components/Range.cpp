/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** Range
*/

#include "components/Range.hpp"

namespace rtype::components
{
    Range::Range(float max) :
        _max(max)
    {
    }

    Range::Range(Range &&other) noexcept :
        _max(other._max)
    {
    }

    auto Range::operator=(const Range &other) -> Range &
    {
        if (this != &other) {
            this->_max = other._max;
        }
        return *this;
    }

    auto Range::operator=(Range &&other) noexcept -> Range &
    {
        if (this != &other) {
            this->_max = other._max;
        }
        return *this;
    }

    auto Range::getMax() const -> float
    {
        return this->_max;
    }

    auto Range::setMax(float max) -> void
    {
        this->_max = max;
    }
}
