/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Binder
*/

#include "managers/ServerBinder.hpp"
#include "systems/WeaponSystem.hpp"
#include "systems/WaveSystem.hpp"
#include "systems/CleanupSystem.hpp"

namespace server::managers
{
    auto bindServerComponents(engine::managers::ComponentFactory &factory) -> void
    {
        engine::managers::bindEngineComponents(factory);
        rtype::managers::bindRTypeComponents(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Server", MY_YELLOW) + " Components");

        factory.bindComponent(
            "behavior",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<server::components::AIPattern>();
            },
            [](engine::managers::EntityBuilder &, const engine::config::JsonObject &) -> void {
                // float minY = (float)(config["min_y"]);
                // float maxY = (float)(config["max_y"]);
                // float freq = (float)(config["frequency"]);

                // builder.with<rtype::components::EntityAI>(minY, maxY, freq);
            });
    }

    auto bindServerSystems(engine::managers::SystemFactory &factory) -> void
    {
        engine::managers::bindEngineSystems(factory);
        rtype::managers::bindRTypeSystems(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Server", MY_YELLOW) + " Systems");

        factory.bindSystem("WeaponSystem", [](const auto &e, engine::ecs::Registry &r) -> void {
            r.addSystem<engine::components::Position, rtype::components::Weapon>(server::systems::WeaponSystem(e));
        });

        factory.bindSystem("WaveSystem", [](const auto &e, engine::ecs::Registry &r) -> void {
            engine::config::JsonObject levelConfig(std::string("config/scenes/maps/level_1-server.json")); //! tout moche pas beau

            r.addSystem<>(server::systems::WaveSystem(e, levelConfig));
        });

        factory.bindSystem("CleanupSystem", [](const auto &e, engine::ecs::Registry &r) -> void {
            r.addSystem<engine::components::Position>(server::systems::CleanupSystem(e));
        });
    }
}
