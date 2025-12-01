/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** CollisionUtils
*/

#pragma once

#include "components/Collider.hpp"
#include "components/Position.hpp"

namespace maths
{
    /**
     * @brief Check for AABB collision between two entities
     *
     * @param p1 Position of the first entity
     * @param c1 Collider of the first entity
     * @param p2 Position of the second entity
     * @param c2 Collider of the second entity
     * @return true if there is a collision
     * @return false otherwise
     */
    inline auto checkAABB(const components::Position &p1, const components::Collider &c1, const components::Position &p2, const components::Collider &c2) -> bool
    {
        return (p1.getX() < p2.getX() + c2.getWidth() && p1.getX() + c1.getWidth() > p2.getX() && p1.getY() < p2.getY() + c2.getHeight() && p1.getY() + c1.getHeight() > p2.getY());
    }
    //! https://stackoverflow.com/questions/22512319/what-is-aabb-collision-detection
}
