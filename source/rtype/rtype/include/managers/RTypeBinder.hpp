/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Binder
*/

#pragma once

#include "components/Collider.hpp"
#include "components/Controllable.hpp"
#include "components/Damage.hpp"
#include "components/Life.hpp"
#include "components/NetworkID.hpp"
#include "components/Position.hpp"
#include "components/Scale.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"
#include "components/Weapon.hpp"
#include "components/Life.hpp"
#include "components/Damage.hpp"
#include "config/JsonObjectIterator.hpp"
#include "managers/ComponentFactory.hpp"

namespace rtype::managers
{
    /**
     * @brief Bind RType components to the factory
     *
     * @param factory The component factory
     */
    auto bindRTypeComponents(engine::managers::ComponentFactory &factory) -> void;
}
