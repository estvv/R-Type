/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GraphicBinder
*/

#pragma once

#include <cstdint>
#include <random>

#include "logger/Logger.hpp"

#include "library/IInput.hpp"

#include "components/Animation.hpp"
#include "components/Camera.hpp"
#include "components/Clickable.hpp"
#include "components/Hitbox.hpp"
#include "components/MenuID.hpp"
#include "components/Rectangle.hpp"
#include "components/Rotation.hpp"
#include "components/State.hpp"
#include "components/Text.hpp"
#include "components/TextInput.hpp"

#include "systems/AnimationSystem.hpp"
#include "systems/BackgroundRenderingSystem.hpp"
#include "systems/CameraEndSystem.hpp"
#include "systems/CameraStartSystem.hpp"
#include "systems/ClearScreenSystem.hpp"
#include "systems/DrawingEndSystem.hpp"
#include "systems/DrawingStartSystem.hpp"
#include "systems/HighlightRenderingSystem.hpp"
#include "systems/RectRenderingSystem.hpp"
#include "systems/SpriteRenderingSystem.hpp"
#include "systems/TextInputSystem.hpp"
#include "systems/TextRenderingSystem.hpp"

#include "managers/ComponentFactory.hpp"
#include "managers/SystemFactory.hpp"

namespace graphic::managers
{
    /**
     * @brief Bind Graphic components to the factory
     *
     * @param factory The component factory
     */
    auto bindGraphicComponents(engine::managers::ComponentFactory &factory) -> void;

    /**
     * @brief Bind Graphic systems to the factory
     *
     * @param factory The system factory
     * @param graphics The graphics rendering interface
     * @param isAzerty If keyboard is azerty
     */
    auto bindGraphicSystems(engine::managers::SystemFactory &factory, const std::shared_ptr<graphic::library::IRender> &graphics, const std::shared_ptr<graphic::library::IInput> &input, bool isAzerty)
        -> void;
}
