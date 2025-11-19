/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** ColorRGBA
*/

#include "utils/ColorRGBA.hpp"

namespace utils
{
    ColorRGBA::ColorRGBA(float r, float g, float b, float a) :
        _r(r), _g(g), _b(b), _a(a)
    {
    }

    auto ColorRGBA::operator==(const ColorRGBA &other) const -> bool
    {
        return (this->_r == other._r && this->_g == other._g && this->_b == other._b && this->_a == other._a);
    }

    auto ColorRGBA::operator!=(const ColorRGBA &other) const -> bool
    {
        return !(*this == other);
    }

    auto ColorRGBA::operator+(const ColorRGBA &other) const -> ColorRGBA
    {
        return ColorRGBA(this->_r + other._r, this->_g + other._g, this->_b + other._b, this->_a + other._a);
    }

    auto ColorRGBA::operator-(const ColorRGBA &other) const -> ColorRGBA
    {
        return ColorRGBA(this->_r - other._r, this->_g - other._g, this->_b - other._b, this->_a - other._a);
    }

    auto ColorRGBA::operator*(float coeff) const -> ColorRGBA
    {
        return ColorRGBA(this->_r * coeff, this->_g * coeff, this->_b * coeff, this->_a * coeff);
    }

    auto ColorRGBA::operator/(float coeff) const -> ColorRGBA
    {
        return ColorRGBA(this->_r / coeff, this->_g / coeff, this->_b / coeff, this->_a / coeff);
    }

    float ColorRGBA::getR(void) const
    {
        return this->_r;
    }

    float ColorRGBA::getG(void) const
    {
        return this->_g;
    }

    float ColorRGBA::getB(void) const
    {
        return this->_b;
    }

    float ColorRGBA::getA(void) const
    {
        return this->_a;
    }

    void ColorRGBA::setR(float r)
    {
        this->_r = r;
    }

    void ColorRGBA::setG(float g)
    {
        this->_g = g;
    }

    void ColorRGBA::setB(float b)
    {
        this->_b = b;
    }

    void ColorRGBA::setA(float a)
    {
        this->_a = a;
    }
}
