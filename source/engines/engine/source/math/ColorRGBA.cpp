/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ColorRGBA
*/

#include "math/ColorRGBA.hpp"

namespace engine::math
{
    auto operator<<(std::ostream &os, const ColorRGBA &color) -> std::ostream &
    {
        return os << "ColorRGBA: (R: " << color.getR() << ", G: " << color.getG() << ", B: " << color.getB() << ", A: " << color.getA() << ")";
    }

    ColorRGBA::ColorRGBA(float r, float g, float b, float a) :
        _r(r), _g(g), _b(b), _a(a)
    {
    }

    ColorRGBA::ColorRGBA(const ColorRGBA &other) :
        _r(other._r), _g(other._g), _b(other._b), _a(other._a)
    {
    }

    ColorRGBA::ColorRGBA(ColorRGBA &&other) :
        _r(std::move(other._r)), _g(std::move(other._g)), _b(std::move(other._b)), _a(std::move(other._a))
    {
    }

    auto ColorRGBA::operator=(const ColorRGBA &other) -> ColorRGBA &
    {
        if (this != &other) {
            this->_r = other._r;
            this->_g = other._g;
            this->_b = other._b;
            this->_a = other._a;
        }
        return *this;
    }

    auto ColorRGBA::operator=(ColorRGBA &&other) -> ColorRGBA &
    {
        if (this != &other) {
            this->_r = std::move(other._r);
            this->_g = std::move(other._g);
            this->_b = std::move(other._b);
            this->_a = std::move(other._a);
        }
        return *this;
    }

    auto ColorRGBA::operator==(const ColorRGBA &other) const -> bool
    {
        return (this->_r == other._r && this->_g == other._g && this->_b == other._b && this->_a == other._a);
    }

    auto ColorRGBA::operator!=(const ColorRGBA &other) const -> bool
    {
        return !(*this == other);
    }

    auto ColorRGBA::operator+(float value) -> ColorRGBA
    {
        return {this->_r + value, this->_g + value, this->_b + value, this->_a + value};
    }

    auto ColorRGBA::operator+(const ColorRGBA &other) const -> ColorRGBA
    {
        return {this->_r + other._r, this->_g + other._g, this->_b + other._b, this->_a + other._a};
    }

    auto ColorRGBA::operator+=(float value) -> ColorRGBA &
    {
        this->_r += value;
        this->_g += value;
        this->_b += value;
        this->_a += value;
        return *this;
    }

    auto ColorRGBA::operator+=(const ColorRGBA &other) -> ColorRGBA &
    {
        this->_r += other._r;
        this->_g += other._g;
        this->_b += other._b;
        this->_a += other._a;
        return *this;
    }

    auto ColorRGBA::operator-(float value) -> ColorRGBA
    {
        return {this->_r - value, this->_g - value, this->_b - value, this->_a - value};
    }

    auto ColorRGBA::operator-(const ColorRGBA &other) const -> ColorRGBA
    {
        return {this->_r - other._r, this->_g - other._g, this->_b - other._b, this->_a - other._a};
    }

    auto ColorRGBA::operator-=(float value) -> ColorRGBA &
    {
        this->_r -= value;
        this->_g -= value;
        this->_b -= value;
        this->_a -= value;
        return *this;
    }

    auto ColorRGBA::operator-=(const ColorRGBA &other) -> ColorRGBA &
    {
        this->_r -= other._r;
        this->_g -= other._g;
        this->_b -= other._b;
        this->_a -= other._a;
        return *this;
    }

    auto ColorRGBA::operator*(float coeff) const -> ColorRGBA
    {
        return {this->_r * coeff, this->_g * coeff, this->_b * coeff, this->_a * coeff};
    }

    auto ColorRGBA::operator*=(float coeff) -> ColorRGBA &
    {
        this->_r *= coeff;
        this->_g *= coeff;
        this->_b *= coeff;
        this->_a *= coeff;
        return *this;
    }

    auto ColorRGBA::operator/(float coeff) const -> ColorRGBA
    {
        return {this->_r / coeff, this->_g / coeff, this->_b / coeff, this->_a / coeff};
    }

    auto ColorRGBA::operator/=(float coeff) -> ColorRGBA &
    {
        this->_r /= coeff;
        this->_g /= coeff;
        this->_b /= coeff;
        this->_a /= coeff;
        return *this;
    }

    auto ColorRGBA::getR(void) const -> float
    {
        return this->_r;
    }

    auto ColorRGBA::getG(void) const -> float
    {
        return this->_g;
    }

    auto ColorRGBA::getB(void) const -> float
    {
        return this->_b;
    }

    auto ColorRGBA::getA(void) const -> float
    {
        return this->_a;
    }

    auto ColorRGBA::setR(float r) -> void
    {
        this->_r = r;
    }

    auto ColorRGBA::setG(float g) -> void
    {
        this->_g = g;
    }

    auto ColorRGBA::setB(float b) -> void
    {
        this->_b = b;
    }

    auto ColorRGBA::setA(float a) -> void
    {
        this->_a = a;
    }

    auto ColorRGBA::lerp(const ColorRGBA &start, const ColorRGBA &end, float t) -> ColorRGBA
    {
        return {
            start.getR() + (end.getR() - start.getR()) * t,
            start.getG() + (end.getG() - start.getG()) * t,
            start.getB() + (end.getB() - start.getB()) * t,
            start.getA() + (end.getA() - start.getA()) * t
        };
    }
}
