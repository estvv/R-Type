/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Binder
*/

#pragma once

#include "components/Camera.hpp"
#include "components/Drawable.hpp"
#include "components/ParallaxLayer.hpp"
#include "components/Text.hpp"
#include "components/Clickable.hpp"
#include "managers/ComponentFactory.hpp"
#include "managers/RTypeBinder.hpp"

namespace client::managers
{
    /**
     * @brief Bind client components to the factory
     *
     * @param factory The component factory
     */
    auto bindClientComponents(engine::managers::ComponentFactory &factory) -> void;
}
