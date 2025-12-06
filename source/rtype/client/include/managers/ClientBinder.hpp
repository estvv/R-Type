/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Binder
*/

#pragma once

#include "managers/ComponentFactory.hpp"
#include "managers/RTypeBinder.hpp"
#include "components/Drawable.hpp"
#include "components/ParallaxLayer.hpp"

namespace client::managers
{
    auto bindClientComponents(engine::managers::ComponentFactory &factory) -> void;
}
