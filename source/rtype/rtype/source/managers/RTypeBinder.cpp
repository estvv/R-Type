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

                if (typeStr == "ENEMY" || typeStr == "enemy") {
                    hitboxType = HITBOX_TYPE::ENEMY;
                } else if (typeStr == "ALLY" || typeStr == "ally") {
                    hitboxType = HITBOX_TYPE::ALLY;
                } else if (typeStr == "PLAYER" || typeStr == "player") {
                    hitboxType = HITBOX_TYPE::PLAYER;
                } else {
                    hitboxType = HITBOX_TYPE::NONE;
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
    }
}
