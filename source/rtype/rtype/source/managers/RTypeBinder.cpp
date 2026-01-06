/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** RTypeBinder
*/

#include "managers/RTypeBinder.hpp"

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
            "collider",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Collider>();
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

                float width = static_cast<float>(config["size"]["w"]);
                float height = static_cast<float>(config["size"]["h"]);
                float xOffset = static_cast<float>(config["offset"]["x"]);
                float yOffset = static_cast<float>(config["offset"]["y"]);

                builder.with<rtype::components::Collider>(width, height, xOffset, yOffset, hitboxType);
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
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float speed = static_cast<float>(config["speed"]);

                builder.with<rtype::components::Controllable>(speed);
            });

        factory.bindComponent(
            "weapon",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Weapon>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                uint8_t projectile_ref = static_cast<uint8_t>(config["projectile_ref"]);
                uint8_t fire_rate = static_cast<uint8_t>(config["fire_rate"]);
                int8_t vx = static_cast<int8_t>(config["velocity"]["x"]);
                int8_t vy = static_cast<int8_t>(config["velocity"]["y"]);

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

        factory.bindSystem("CollisionSystem", [](const auto &e, engine::ecs::Registry &r) -> void {
            r.addSystem<engine::components::Position, rtype::components::Collider, game::components::NetworkID, engine::components::Scale>(rtype::systems::CollisionSystem(e));
        });
    }
}
