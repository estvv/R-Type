/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Binder
*/

#pragma once

#include "managers/ComponentFactory.hpp"
#include "components/Position.hpp"
#include "components/Velocity.hpp"
#include "components/Life.hpp"
#include "components/Collider.hpp"
#include "components/Controllable.hpp"
#include "config/JsonObjectIterator.hpp"

namespace rtype::managers
{
    auto bindRTypeComponents(engine::managers::ComponentFactory &factory) -> void;
}
