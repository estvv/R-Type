/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** EngineBinder
*/

#include "managers/EngineBinder.hpp"

namespace engine::managers
{
    auto bindEngineComponents(engine::managers::ComponentFactory &factory) -> void
    {
        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Engine", MY_YELLOW) + " Components");

        factory.bindComponent(
            "position",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<engine::components::Position>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                auto x = static_cast<uint16_t>(config["x"]);
                auto y = static_cast<uint16_t>(config["y"]);

                builder.with<engine::components::Position>(x, y);
            });

        factory.bindComponent(
            "scale",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<engine::components::Scale>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float factor = static_cast<float>(config["factor"]);

                builder.with<engine::components::Scale>(factor);
            });

        factory.bindComponent(
            "layer",
            [](engine::ecs::Registry &) -> void {
                // r.registerComponent<engine::components::Layer>();
            },
            [](engine::managers::EntityBuilder &, const engine::config::JsonObject &) -> void {
                // uint8_t id = static_cast<uint8_t>(config["value"]);

                // builder.with<engine::components::Layer>(id);
            });
    }

    auto bindEngineSystems(engine::managers::SystemFactory &) -> void
    {
        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Engine", MY_YELLOW) + " Systems");
    }
}
