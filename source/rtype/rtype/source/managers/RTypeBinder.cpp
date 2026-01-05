/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Binder
*/

#include "managers/RTypeBinder.hpp"

namespace rtype::managers
{
    auto bindRTypeComponents(engine::managers::ComponentFactory &factory) -> void
    {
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
                } else if (typeStr == "player" || typeStr == "PLAYER") {
                    hitboxType = HITBOX_TYPE::PLAYER;
                } else if (typeStr == "bullet" || typeStr == "BULLET") {
                    hitboxType = HITBOX_TYPE::BULLET;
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
            "network",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<game::components::NetworkID>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int id = static_cast<int>(config["id"]);

                builder.with<game::components::NetworkID>(id);
            });

        factory.bindComponent(
            "weapon",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Weapon>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int projectile_ref = static_cast<int>(config["projectile_ref"]);

                builder.with<rtype::components::Weapon>(projectile_ref);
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
    }
}
