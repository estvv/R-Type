/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Binder
*/

#include "managers/ClientBinder.hpp"

namespace client::managers
{
    auto bindClientComponents(engine::managers::ComponentFactory &factory) -> void
    {
        rtype::managers::bindRTypeComponents(factory);

        factory.bindComponent(
            "render",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Drawable>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string key = (std::string)(config["key"]);
                float x = (float)(config["rect"]["x"]);
                float y = (float)(config["rect"]["y"]);
                float width = (float)(config["rect"]["w"]);
                float height = (float)(config["rect"]["h"]);

                builder.with<graphic::components::Drawable>(key, x, y, width, height);
            });

        factory.bindComponent(
            "animator",
            [](engine::ecs::Registry &) -> void {
            },
            [](engine::managers::EntityBuilder &, const engine::config::JsonObject &) -> void {
            });

        factory.bindComponent(
            "parallax",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::ParallaxLayer>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float speed = (float)(config["speed"]);

                builder.with<rtype::components::ParallaxLayer>(speed);
            });

        factory.bindComponent(
            "camera",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Camera>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float zoom = (float)config["zoom"];
                float offsetX = (float)config["offset"]["x"];
                float offsetY = (float)config["offset"]["y"];

                builder.with<graphic::components::Camera>(zoom, offsetX, offsetY);
            });

        factory.bindComponent(
            "text",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Text>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string text = (std::string)(config["value"]);

                builder.with<graphic::components::Text>(text, 10, engine::math::DEFAULT_BLACK, engine::math::ColorRGBA(255, 255, 255, 200));
            });

        factory.bindComponent(
            "callback",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<client::components::Clickable>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string action = (std::string)(config["action"]);

                builder.with<client::components::Clickable>(action);
            }
        );
    }
}
