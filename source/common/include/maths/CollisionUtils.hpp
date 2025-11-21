/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** CollisionUtils
*/

#pragma once

#include "components/Position.hpp"
#include "components/Collider.hpp"

namespace maths
{
    inline bool checkAABB(const components::Position& p1, const components::Collider& c1, const components::Position& p2, const components::Collider& c2)
    {
        return (p1.getX() < p2.getX() + c2.getWidth() && p1.getX() + c1.getWidth() > p2.getX() && p1.getY() < p2.getY() + c2.getHeight() && p1.getY() + c1.getHeight() > p2.getY());
    }
}
