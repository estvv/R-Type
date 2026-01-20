/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeBinder
*/

#pragma once

#include "components/Controllable.hpp"
#include "components/Damage.hpp"
#include "components/Latency.hpp"
#include "components/Life.hpp"
#include "components/NetworkID.hpp"
#include "components/PlayerStats.hpp"
#include "components/Position.hpp"
#include "components/PowerUp.hpp"
#include "components/Range.hpp"
#include "components/Rate.hpp"
#include "components/Rectangle.hpp"
#include "components/Scale.hpp"
#include "components/Speed.hpp"
#include "components/State.hpp"
#include "components/Type.hpp"
#include "components/Velocity.hpp"
#include "components/Weapon.hpp"

#include "systems/HitboxSystem.hpp"
#include "systems/MovementSystem.hpp"

#include "managers/ComponentFactory.hpp"
#include "managers/GameBinder.hpp"
#include "managers/SystemFactory.hpp"

#include "config/JsonObjectIterator.hpp"

namespace rtype::managers
{
    /**
     * @brief Bind RType components to the factory
     *
     * @param factory The component factory
     */
    auto bindRTypeComponents(engine::managers::ComponentFactory &factory) -> void;

    /**
     * @brief Bind RType systems to the factory
     *
     * @param factory The system factory
     */
    auto bindRTypeSystems(engine::managers::SystemFactory &factory) -> void;
}
