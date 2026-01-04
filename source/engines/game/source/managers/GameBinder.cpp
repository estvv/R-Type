/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameBinder
*/

#include "managers/GameBinder.hpp"

namespace game::managers
{
    auto bindGameComponents(engine::managers::ComponentFactory &factory) -> void
    {
        engine::managers::bindEngineComponents(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Game", MY_YELLOW) + " Components");

        factory.bindComponent(
            "velocity",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<game::components::Velocity>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float x = static_cast<int8_t>(config["x"]);
                float y = static_cast<int8_t>(config["y"]);

                builder.with<game::components::Velocity>(x, y);
            });

        factory.bindComponent(
            "network",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<game::components::NetworkID>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int id = static_cast<int>(config["id"]);

                builder.with<game::components::NetworkID>(id);
            });
    }

    auto bindGameSystems(engine::managers::SystemFactory &factory) -> void
    {
        engine::managers::bindEngineSystems(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Game", MY_YELLOW) + " Systems");
    }
}
