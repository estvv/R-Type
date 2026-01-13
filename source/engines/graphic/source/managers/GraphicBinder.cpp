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
                float w = static_cast<float>(config["rect"]["w"]);
                float h = static_cast<float>(config["rect"]["h"]);

                builder.with<graphic::components::Drawable>(key, x, y, w, h);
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
                float fontSize = config.hasKey("size") ? static_cast<float>(config["size"]) : 20.0F;

                builder.with<graphic::components::Text>(text, fontSize, engine::math::DEFAULT_BLACK, engine::math::DEFAULT_TRANSPARENT);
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

        factory.bindComponent(
            "background",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Background>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &) -> void {
                builder.with<graphic::components::Background>();
            });
    }

    auto bindGraphicSystems(engine::managers::SystemFactory &factory, const std::shared_ptr<graphic::library::IRender> &graphics) -> void
    {
        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Graphic", MY_YELLOW) + " Systems");

        factory.bindSystem("DrawingStartSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<>(graphic::systems::DrawingStartSystem(graphics));
        });

        factory.bindSystem("BackgroundRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, graphic::components::Drawable, engine::components::Rectangle, graphic::components::Background, engine::components::Scale>(
                graphic::systems::BackgroundRenderingSystem(graphics));
        });

        factory.bindSystem("CameraStartSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<graphic::components::Camera, engine::components::Position, engine::components::Scroll>(graphic::systems::CameraStartSystem(graphics));
        });

        factory.bindSystem("ClearScreenSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<>(graphic::systems::ClearScreenSystem(graphics));
        });

        factory.bindSystem("RectRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, engine::components::Rectangle, engine::components::Scale>(graphic::systems::RectRenderingSystem(graphics));
        });

        factory.bindSystem("SpriteRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, graphic::components::Drawable, engine::components::Rectangle, engine::components::Scale>(graphic::systems::SpriteRenderingSystem(graphics));
        });

        factory.bindSystem("TextRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, graphic::components::Text>(graphic::systems::TextRenderingSystem(graphics));
        });

        factory.bindSystem("CameraEndSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<graphic::components::Camera>(graphic::systems::CameraEndSystem(graphics));
        });

        factory.bindSystem("DrawingEndSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<>(graphic::systems::DrawingEndSystem(graphics));
        });
    }
}
