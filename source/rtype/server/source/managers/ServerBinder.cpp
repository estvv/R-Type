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
                std::map<server::components::AIPatternType, std::unordered_map<std::string, float>> params;

                for (const auto &p : config.getArray()) {
                    try {
                        std::string pStr = static_cast<std::string>(p);
                        if (pStr == "vertical") {
                            type |= server::components::AIPatternType::VERTICAL;
                        } else if (pStr == "shoot_on_sight") {
                            type |= server::components::AIPatternType::SHOOT_ON_SIGHT;
                        } else if (static_cast<std::string>(p) == "tracker") {
                            type |= server::components::AIPatternType::TRACKER;
                        } else if (static_cast<std::string>(p) == "patrol_attack") {
                            type |= server::components::AIPatternType::PATROL_ATTACK;
                        } else if (static_cast<std::string>(p) == "guard") {
                            type |= server::components::AIPatternType::GUARD;
                        } else if (static_cast<std::string>(p) == "boss") {
                            type |= server::components::AIPatternType::BOSS;
                        }
                    } catch (const engine::errors::BadTypeError &) {
                        if (p.hasKey("type")) {
                            std::string typeStr = static_cast<std::string>(p["type"]);
                            server::components::AIPatternType currentType = server::components::AIPatternType::NONE;

                            if (typeStr == "vertical") {
                                currentType = server::components::AIPatternType::VERTICAL;
                            } else if (typeStr == "shoot_on_sight") {
                                currentType = server::components::AIPatternType::SHOOT_ON_SIGHT;
                            } else if (typeStr == "boss") {
                                currentType = server::components::AIPatternType::BOSS;
                            } else if (typeStr == "tracker") {
                                currentType = server::components::AIPatternType::TRACKER;
                            } else if (typeStr == "patrol_attack") {
                                currentType = server::components::AIPatternType::PATROL_ATTACK;
                            } else if (typeStr == "guard") {
                                currentType = server::components::AIPatternType::GUARD;
                            }

                            if (currentType != server::components::AIPatternType::NONE) {
                                type |= currentType;

                                for (const auto &key : p.getKeys()) {
                                    if (key == "type")
                                        continue;
                                    try {
                                        float val = static_cast<float>(p[key]);
                                        params[currentType][key] = val;
                                    } catch (const std::exception &) {
                                        engine::logger::Logger::warn("Invalid parameter value for AI Pattern '" + typeStr + "' param '" + key + "'");
                                    }
                                }
                            }
                        }
                    }
                }

                builder.with<server::components::AIPattern>(type, params);
            });
    }

    auto bindServerSystems(engine::managers::SystemFactory &factory, const std::shared_ptr<game::network::handlers::ServerHandler> &handler) -> void
    {
        engine::managers::bindEngineSystems(factory);
        rtype::managers::bindRTypeSystems(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Server", MY_YELLOW) + " Systems");

        factory.bindSystem("WeaponSystem", [](const auto &e, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, rtype::components::Weapon>(server::systems::WeaponSystem(e));
        });

        factory.bindSystem("WaveSystem", [](const auto &e, engine::ecs::Registry &r, const engine::config::JsonObject &config) -> void {
            r.addSystem<>(server::systems::WaveSystem(e, config));
        });

        factory.bindSystem("CleanupSystem", [](const auto &e, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position>(server::systems::CleanupSystem(e));
        });

        factory.bindSystem("AISystem", [](const auto &e, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, game::components::Velocity, server::components::AIPattern, rtype::components::Weapon, rtype::components::Speed, rtype::components::Range,
                        rtype::components::Rate, rtype::components::Hitbox, rtype::components::Life, engine::components::State>(server::systems::AISystem(e));
        });

        factory.bindSystem("PlayerBoundarySystem", [](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, engine::components::Rectangle, rtype::components::Controllable>(server::systems::PlayerBoundarySystem());
        });

        factory.bindSystem("MetadataSystem", [handler](const auto &e, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<game::components::NetworkID, engine::components::Text>(server::systems::MetadataSystem(e, handler));
        });
    }
}
