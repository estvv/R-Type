/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Hitbox
*/

#include "components/Hitbox.hpp"

namespace rtype::components
{
    Hitbox::Hitbox(float margingTop, float margingRight, float margingBottom, float margingLeft, HitboxType type, HitboxType mask) :
        _topMargin(margingTop), _rightMargin(margingRight), _bottomMargin(margingBottom), _leftMargin(margingLeft), _type(type), _mask(mask)
    {
        this->addStateMargins("DEFAULT", margingTop, margingRight, margingBottom, margingLeft);
    }

    Hitbox::Hitbox(Hitbox &&other) noexcept :
        _topMargin(other._topMargin), _rightMargin(other._rightMargin), _bottomMargin(other._bottomMargin), _leftMargin(other._leftMargin), _type(other._type), _mask(other._mask)
    {
        other._topMargin = 0.0F;
        other._rightMargin = 0.0F;
        other._bottomMargin = 0.0F;
        other._leftMargin = 0.0F;
        other._type = HitboxType::NONE;
        other._mask = HitboxType::NONE;
    }

    auto Hitbox::operator=(const Hitbox &other) -> Hitbox &
    {
        if (this != &other) {
            this->_topMargin = other._topMargin;
            this->_rightMargin = other._rightMargin;
            this->_bottomMargin = other._bottomMargin;
            this->_leftMargin = other._leftMargin;
            this->_type = other._type;
            this->_mask = other._mask;
        }
        return *this;
    }

    auto Hitbox::operator=(Hitbox &&other) noexcept -> Hitbox &
    {
        if (this != &other) {
            this->_topMargin = other._topMargin;
            this->_rightMargin = other._rightMargin;
            this->_bottomMargin = other._bottomMargin;
            this->_leftMargin = other._leftMargin;
            this->_type = other._type;
            this->_mask = other._mask;

            other._topMargin = 0.0F;
            other._rightMargin = 0.0F;
            other._bottomMargin = 0.0F;
            other._leftMargin = 0.0F;
            other._type = HitboxType::NONE;
            other._mask = HitboxType::NONE;
        }
        return *this;
    }

    auto Hitbox::addStateMargins(const std::string &state, float topMargin, float rightMargin, float bottomMargin, float leftMargin) -> void
    {
        this->_stateMargins[state] = {topMargin, rightMargin, bottomMargin, leftMargin};
    }

    auto Hitbox::updateStateMargins(const std::string &state) -> void
    {
        auto it = this->_stateMargins.find(state);

        if (it == this->_stateMargins.end()) {
            it = this->_stateMargins.find("DEFAULT");
        }

        if (it != this->_stateMargins.end()) {
            const auto &vals = it->second;
            if (vals.size() >= 4) {
                this->_topMargin = vals[0];
                this->_rightMargin = vals[1];
                this->_bottomMargin = vals[2];
                this->_leftMargin = vals[3];
            }
        }
    }

    auto Hitbox::getTopMargin(void) const -> float
    {
        return this->_topMargin;
    }

    auto Hitbox::getRightMargin(void) const -> float
    {
        return this->_rightMargin;
    }

    auto Hitbox::getBottomMargin(void) const -> float
    {
        return this->_bottomMargin;
    }

    auto Hitbox::getLeftMargin(void) const -> float
    {
        return this->_leftMargin;
    }

    auto Hitbox::getType(void) const -> HitboxType
    {
        return this->_type;
    }

    auto Hitbox::getMask(void) const -> HitboxType
    {
        return this->_mask;
    }

    auto Hitbox::setTopMargin(float topMargin) -> void
    {
        this->_topMargin = topMargin;
    }

    auto Hitbox::setRightMargin(float rightMargin) -> void
    {
        this->_rightMargin = rightMargin;
    }

    auto Hitbox::setBottomMargin(float bottomMargin) -> void
    {
        this->_bottomMargin = bottomMargin;
    }

    auto Hitbox::setLeftMargin(float leftMargin) -> void
    {
        this->_leftMargin = leftMargin;
    }

    auto Hitbox::setType(HitboxType type) -> void
    {
        this->_type = type;
    }

    auto Hitbox::setMask(HitboxType mask) -> void
    {
        this->_mask = mask;
    }

    auto Hitbox::collidesWith(HitboxType otherType) const -> bool
    {
        return static_cast<bool>(this->_mask & otherType);
    }
}
