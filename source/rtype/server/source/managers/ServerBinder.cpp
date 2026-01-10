/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Binder
*/

#include "managers/ServerBinder.hpp"

namespace server::managers
{
    auto bindServerComponents(engine::managers::ComponentFactory &factory) -> void
    {
        engine::managers::bindEngineComponents(factory);
        rtype::managers::bindRTypeComponents(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Server", MY_YELLOW) + " Components");

        factory.bindComponent(
            "patterns",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<server::components::AIPattern>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                server::components::AIPatternType type = server::components::AIPatternType::NONE;

                for (const auto &p : config.getArray()) {
                    if (static_cast<std::string>(p) == "vertical") {
                        type |= server::components::AIPatternType::VERTICAL;
                    } else if (static_cast<std::string>(p) == "shoot_on_sight") {
                        type |= server::components::AIPatternType::SHOOT_ON_SIGHT;
                    }
                }

                builder.with<server::components::AIPattern>(type);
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

        factory.bindSystem("AISystem", [](const auto &e, engine::ecs::Registry &r) -> void {
            r.addSystem<engine::components::Position, game::components::Velocity, server::components::AIPattern, rtype::components::Weapon, rtype::components::Speed>(server::systems::AISystem(e));
        });

        factory.bindSystem("TrackerSystem", [](const auto &e, engine::ecs::Registry &r) -> void {
            r.addSystem<engine::components::Position, game::components::Velocity, rtype::components::Tracker, game::components::NetworkID>(server::systems::TrackerSystem(e));
        });
    }
}
