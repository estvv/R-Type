/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ServerBinder
*/

#pragma once

#include "components/AIPattern.hpp"
#include "managers/ComponentFactory.hpp"
#include "managers/RTypeBinder.hpp"

namespace server::managers
{
    /**
     * @brief Bind server components
     *
     * @param factory The component factory
     */
    auto bindServerComponents(engine::managers::ComponentFactory &factory) -> void;
}
