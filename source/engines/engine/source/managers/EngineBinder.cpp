/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EngineBinder
*/

#include "managers/EngineBinder.hpp"

namespace engine::managers
{
    auto bindEngineComponents(engine::managers::ComponentFactory &factory) -> void
    {
        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Engine", MY_YELLOW) + " Components");

        factory.bindComponent(
            "position",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<engine::components::Position>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                auto x = static_cast<int16_t>(config["x"]);
                auto y = static_cast<int16_t>(config["y"]);

                builder.with<engine::components::Position>(x, y);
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

        factory.bindComponent(
            "layer",
            [](engine::ecs::Registry &) -> void {
                // r.registerComponent<engine::components::Layer>();
            },
            [](engine::managers::EntityBuilder &, const engine::config::JsonObject &) -> void {
                // uint8_t id = static_cast<uint8_t>(config["value"]);

                // builder.with<engine::components::Layer>(id);
            });

        factory.bindComponent(
            "viewport",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<engine::components::Viewport>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float w = static_cast<float>(config["w"]);
                float h = static_cast<float>(config["h"]);

                builder.with<engine::components::Viewport>(w, h);
            });

        factory.bindComponent(
            "scroll",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<engine::components::Scroll>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float speed = static_cast<float>(config["speed"]);
                float offset = static_cast<float>(config["offset"]);
                float stopX = static_cast<float>(config["stop_x"]);

                builder.with<engine::components::Scroll>(speed, offset, stopX);
            });

        factory.bindComponent(
            "rectangle",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<engine::components::Rectangle>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float w = static_cast<float>(config["w"]);
                float h = static_cast<float>(config["h"]);

                float r = config.hasKey("color") && config["color"].hasKey("r") ? static_cast<float>(config["color"]["r"]) : 255;
                float g = config.hasKey("color") && config["color"].hasKey("g") ? static_cast<float>(config["color"]["g"]) : 255;
                float b = config.hasKey("color") && config["color"].hasKey("b") ? static_cast<float>(config["color"]["b"]) : 255;
                float a = config.hasKey("color") && config["color"].hasKey("a") ? static_cast<float>(config["color"]["a"]) : 255;

                builder.with<engine::components::Rectangle>(w, h, engine::math::ColorRGBA(r, g, b, a));
            });

        factory.bindComponent(
            "text",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<engine::components::Text>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::string text = static_cast<std::string>(config["value"]);
                float fontSize = config.hasKey("size") ? static_cast<float>(config["size"]) : 20.0F;
                float r = config.hasKey("color") && config["color"].hasKey("r") ? static_cast<float>(config["color"]["r"]) : 255;
                float g = config.hasKey("color") && config["color"].hasKey("g") ? static_cast<float>(config["color"]["g"]) : 255;
                float b = config.hasKey("color") && config["color"].hasKey("b") ? static_cast<float>(config["color"]["b"]) : 255;
                float a = config.hasKey("color") && config["color"].hasKey("a") ? static_cast<float>(config["color"]["a"]) : 255;

                builder.with<engine::components::Text>(text, fontSize, engine::math::ColorRGBA(r, g, b, a), engine::math::DEFAULT_TRANSPARENT);
            });
    }

    auto bindEngineSystems(engine::managers::SystemFactory &factory) -> void
    {
        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Engine", MY_YELLOW) + " Systems");

        factory.bindSystem("ScrollSystem", [](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Scroll>(engine::systems::ScrollSystem());
        });
    }
}
