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
                int id = (int)config["ref"];

                builder.with<rtype::components::Type>(id);
            });

        factory.bindComponent(
            "position",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<components::Position>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float x = (float)(config["x"]);
                float y = (float)(config["y"]);

                builder.with<components::Position>(x, y);
            });

        factory.bindComponent(
            "velocity",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<components::Velocity>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float x = (float)(config["x"]);
                float y = (float)(config["y"]);

                builder.with<components::Velocity>(x, y);
            });

        factory.bindComponent(
            "collider",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<components::Collider>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string typeStr = (std::string)(config["type"]);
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

                float width = (float)(config["size"]["w"]);
                float height = (float)(config["size"]["h"]);
                float xOffset = 0.0F;
                float yOffset = 0.0F;

                xOffset = (float)(config["offset"]["x"]);
                yOffset = (float)(config["offset"]["y"]);

                builder.with<components::Collider>(width, height, xOffset, yOffset, hitboxType);
            });

        factory.bindComponent(
            "damage",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<components::Damage>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int damage = (int)(config["factor"]);

                builder.with<components::Damage>(damage);
            });

        factory.bindComponent(
            "life",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<components::Life>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float health = (float)(config["health"]);
                float maxHealth = (float)(config["maxHealth"]);

                builder.with<components::Life>(health, maxHealth);
            });

        factory.bindComponent(
            "controllable",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<components::Controllable>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float speed = (float)(config["speed"]);

                builder.with<components::Controllable>(speed);
            });

        factory.bindComponent(
            "network",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<game::components::NetworkID>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int id = (int)(config["id"]);

                builder.with<game::components::NetworkID>(id);
            });

        factory.bindComponent(
            "weapon",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<components::Weapon>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string projectile = (std::string)config["projectile"];

                builder.with<components::Weapon>(projectile);
            });

        factory.bindComponent(
            "scale",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<game::components::Scale>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float factor = (float)config["factor"];

                builder.with<game::components::Scale>(factor);
            });

        factory.bindComponent(
            "life",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<components::Life>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float health = (float)config["health"];
                float maxHealth = (float)config["maxHealth"];

                builder.with<components::Life>(health, maxHealth);
            });

        factory.bindComponent(
            "entity_ai",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::EntityAI>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float minY = (float)(config["min_y"]);
                float maxY = (float)(config["max_y"]);
                float freq = (float)(config["frequency"]);

                builder.with<rtype::components::EntityAI>(minY, maxY, freq);
            });
    }
}
