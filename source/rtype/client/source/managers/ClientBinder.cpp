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
                float x = static_cast<float>(config["rect"]["x"]);
                float y = static_cast<float>(config["rect"]["y"]);
                float width = static_cast<float>(config["rect"]["w"]);
                float height = static_cast<float>(config["rect"]["h"]);

                builder.with<graphic::components::Drawable>(key, x, y, width, height);
            });

        factory.bindComponent(
            "animator",
            [](engine::ecs::Registry &) -> void {
            },
            [](engine::managers::EntityBuilder &, const engine::config::JsonObject &) -> void {
            });

        factory.bindComponent(
            "camera",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Camera>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float zoom = static_cast<float>(config["zoom"]);
                float offsetX = static_cast<float>(config["offset"]["x"]);
                float offsetY = static_cast<float>(config["offset"]["y"]);

                builder.with<graphic::components::Camera>(zoom, offsetX, offsetY);
            });

        factory.bindComponent(
            "text",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Text>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string text = static_cast<std::string>(config["value"]);

                builder.with<graphic::components::Text>(text, 10, engine::math::DEFAULT_BLACK, engine::math::ColorRGBA(255, 255, 255, 200));
            });

        factory.bindComponent(
            "callback",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Clickable>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string action = static_cast<std::string>(config["action"]);

                builder.with<graphic::components::Clickable>(action);
            });
    }
}
