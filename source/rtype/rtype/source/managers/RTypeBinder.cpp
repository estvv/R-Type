/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeBinder
*/

#include "managers/RTypeBinder.hpp"
#include "components/Speed.hpp"

namespace rtype::managers
{
    auto bindRTypeComponents(engine::managers::ComponentFactory &factory) -> void
    {
        game::managers::bindGameComponents(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("RType", MY_YELLOW) + " Components");

        factory.bindComponent(
            "type",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Type>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int id = static_cast<int>(config["ref"]);

                builder.with<rtype::components::Type>(id);
            });

        factory.bindComponent(
            "hitbox",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Hitbox>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string typeStr = static_cast<std::string>(config["type"]);
                HITBOX_TYPE hitboxType = HITBOX_TYPE::NONE;

                if (typeStr == "enemy" || typeStr == "ENEMY") {
                    hitboxType = HITBOX_TYPE::ENEMY;
                } else if (typeStr == "ally" || typeStr == "ALLY") {
                    hitboxType = HITBOX_TYPE::ALLY;
                } else if (typeStr == "enemy_bullet" || typeStr == "ENEMY_BULLET") {
                    hitboxType = HITBOX_TYPE::ENEMY_BULLET;
                } else if (typeStr == "ally_bullet" || typeStr == "ALLY_BULLET") {
                    hitboxType = HITBOX_TYPE::ALLY_BULLET;
                } else if (typeStr == "wall" || typeStr == "WALL") {
                    hitboxType = HITBOX_TYPE::WALL;
                }

                float topMargin = static_cast<float>(config["margins"]["top"]);
                float rightMargin = static_cast<float>(config["margins"]["right"]);
                float bottomMargin = static_cast<float>(config["margins"]["bottom"]);
                float leftMargin = static_cast<float>(config["margins"]["left"]);

                builder.with<rtype::components::Hitbox>(topMargin, rightMargin, bottomMargin, leftMargin, hitboxType);
            });

        factory.bindComponent(
            "damage",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Damage>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int damage = static_cast<int>(config["factor"]);

                builder.with<rtype::components::Damage>(damage);
            });

        factory.bindComponent(
            "life",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Life>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int8_t health = static_cast<int8_t>(config["health"]);
                int8_t maxHealth = static_cast<int8_t>(config["maxHealth"]);

                builder.with<rtype::components::Life>(health, maxHealth, 0.0F);
            });

        factory.bindComponent(
            "controllable",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Controllable>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &) -> void {
                builder.with<rtype::components::Controllable>();
            });

        factory.bindComponent(
            "speed",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Speed>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float speed = static_cast<float>(config["speed"]);

                builder.with<rtype::components::Speed>(speed);
            });

        factory.bindComponent(
            "weapon",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Weapon>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                uint8_t projectile_ref = static_cast<uint8_t>(config["projectile_ref"]);
                float fire_rate = static_cast<float>(config["fire_rate"]);
                float vx = static_cast<float>(config["velocity"]["x"]);
                float vy = static_cast<float>(config["velocity"]["y"]);

                builder.with<rtype::components::Weapon>(projectile_ref, fire_rate, vx, vy);
            });
    }

    auto bindRTypeSystems(engine::managers::SystemFactory &factory) -> void
    {
        game::managers::bindGameSystems(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("RType", MY_YELLOW) + " Systems");

        factory.bindSystem("MovementSystem", [](const auto &, engine::ecs::Registry &r) -> void {
            r.addSystem<engine::components::Position, game::components::Velocity>(rtype::systems::MovementSystem());
        });

        factory.bindSystem("HitboxSystem", [](const auto &e, engine::ecs::Registry &r) -> void {
            r.addSystem<engine::components::Position, rtype::components::Hitbox, engine::components::Scale>(rtype::systems::HitboxSystem(e));
        });
    }
}
