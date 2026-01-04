/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GraphicBinder
*/

#include "managers/GraphicBinder.hpp"

namespace graphic::managers
{
    auto bindGraphicComponents(engine::managers::ComponentFactory &factory) -> void
    {
        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Graphic", MY_YELLOW) + " Components");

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

    auto bindGraphicSystems(engine::managers::SystemFactory &factory, const std::shared_ptr<graphic::library::IRender> &graphics) -> void
    {
        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Graphic", MY_YELLOW) + " Systems");

        factory.bindSystem("ClearScreen", [graphics](const auto &, engine::ecs::Registry &r) -> void {
            r.addSystem<>(graphic::systems::ClearScreenSystem(graphics));
        });

        factory.bindSystem("RectRendering", [graphics](const auto &, engine::ecs::Registry &r) -> void {
            r.addSystem<graphic::components::Camera, engine::components::Position, engine::components::Scale>(graphic::systems::RectRenderingSystem(graphics));
        });

        factory.bindSystem("SpriteRendering", [graphics](const auto &, engine::ecs::Registry &r) -> void {
            r.addSystem<graphic::components::Camera, engine::components::Position, graphic::components::Drawable, engine::components::Scale>(graphic::systems::SpriteRenderingSystem(graphics));
        });

        factory.bindSystem("TextRendering", [graphics](const auto &, engine::ecs::Registry &r) -> void {
            r.addSystem<graphic::components::Camera, engine::components::Position, graphic::components::Text>(graphic::systems::TextRenderingSystem(graphics));
        });
    }
}
