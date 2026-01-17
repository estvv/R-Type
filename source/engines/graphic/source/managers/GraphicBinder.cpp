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
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Animation>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                graphic::components::Animation animation;
                std::string key = static_cast<std::string>(config["key"]);

                animation.setKey(key);

                static const std::unordered_map<std::string, graphic::components::STATE_TYPE> stateMap = {{"DEFAULT", graphic::components::STATE_TYPE::DEFAULT},
                                                                                                          {"STRAIGHT_DEFAULT", graphic::components::STATE_TYPE::STRAIGHT_DEFAULT},
                                                                                                          {"DIAG_DEFAULT", graphic::components::STATE_TYPE::DIAG_DEFAULT},
                                                                                                          {"IDLE", graphic::components::STATE_TYPE::IDLE},
                                                                                                          {"MOVING", graphic::components::STATE_TYPE::MOVING},
                                                                                                          {"ATTACKING", graphic::components::STATE_TYPE::ATTACKING},
                                                                                                          {"DYING", graphic::components::STATE_TYPE::DYING},
                                                                                                          {"INVINCIBLE", graphic::components::STATE_TYPE::INVINCIBLE}};

                auto states = config["states"];

                for (const std::string &key : states.getKeys()) {
                    if (stateMap.find(key) != stateMap.end()) {
                        auto data = states[key];
                        float rectX = static_cast<float>(data["rect"]["x"]);
                        float rectY = static_cast<float>(data["rect"]["y"]);
                        float rectW = static_cast<float>(data["rect"]["w"]);
                        float rectH = static_cast<float>(data["rect"]["h"]);
                        bool loop = static_cast<bool>(data["loop"]);
                        int framesCount = static_cast<int>(data["frames_count"]);
                        float duration = static_cast<float>(data["duration"]);

                        animation.addAnimation(stateMap.at(key), rectX, rectY, rectW, rectH, framesCount, duration, loop);
                    }
                }
                animation.playAnimation(graphic::components::STATE_TYPE::DEFAULT);

                builder.with<graphic::components::Animation>(animation);
            });

        factory.bindComponent(
            "state",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::State>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                graphic::components::STATE_TYPE initialState = static_cast<graphic::components::STATE_TYPE>(static_cast<uint8_t>(config["initialState"]));

                builder.with<graphic::components::State>(initialState);
            });

        factory.bindComponent(
            "rotation",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Rotation>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                float angle = static_cast<float>(config["angle"]);

                builder.with<graphic::components::Rotation>(angle);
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
            "text_input",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::TextInput>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                std::size_t maxLen = config.hasKey("maxLen") ? static_cast<std::size_t>((int)config["maxLen"]) : 16;
                std::string defaultValue;

                if (config.hasKey("defaults")) {
                    auto defaults = config["defaults"].getArray();

                    if (!defaults.empty()) {
                        static std::mt19937 rng(std::random_device{}());
                        std::uniform_int_distribution<std::size_t> dist(0, defaults.size() - 1);

                        defaultValue = static_cast<std::string>(defaults[dist(rng)]);
                    }
                }

                builder.with<graphic::components::TextInput>(maxLen, defaultValue);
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
            "highlight",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Highlight>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                bool enabled = config.hasKey("enabled") && static_cast<bool>(config["enabled"]);
                float r = config.hasKey("color") && config["color"].hasKey("r") ? static_cast<float>(config["color"]["r"]) : 255;
                float g = config.hasKey("color") && config["color"].hasKey("g") ? static_cast<float>(config["color"]["g"]) : 255;
                float b = config.hasKey("color") && config["color"].hasKey("b") ? static_cast<float>(config["color"]["b"]) : 255;
                float a = config.hasKey("color") && config["color"].hasKey("a") ? static_cast<float>(config["color"]["a"]) : 255;

                builder.with<graphic::components::Highlight>(enabled, engine::math::ColorRGBA(r, g, b, a));
            });

        factory.bindComponent(
            "hoverable",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Hoverable>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &) -> void {
                builder.with<graphic::components::Hoverable>();
            });

        factory.bindComponent(
            "focusable",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Focusable>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &) -> void {
                builder.with<graphic::components::Focusable>();
            });

        factory.bindComponent(
            "background",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::Background>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &) -> void {
                builder.with<graphic::components::Background>();
            });

        factory.bindComponent(
            "id",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<graphic::components::MenuID>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int id = static_cast<int>(config);

                builder.with<graphic::components::MenuID>(id);
            });
    }

    auto bindGraphicSystems(engine::managers::SystemFactory &factory, const std::shared_ptr<graphic::library::IRender> &graphics, const std::shared_ptr<graphic::library::IInput> &input, bool isAzerty)
        -> void
    {
        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Graphic", MY_YELLOW) + " Systems");

        factory.bindSystem("AnimationSystem", [graphics](const auto &, engine::ecs::Registry &r) -> void {
            r.addSystem<graphic::components::Animation, engine::components::Rectangle, graphic::components::State>(graphic::systems::AnimationSystem(graphics));
        });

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

        factory.bindSystem("ClearScreenSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &config) -> void {
            engine::math::ColorRGBA color = engine::math::DEFAULT_GRAY;

            if (config.hasKey("background")) {
                float red = config["background"].hasKey("r") ? static_cast<float>(config["background"]["r"]) : 0;
                float green = config["background"].hasKey("g") ? static_cast<float>(config["background"]["g"]) : 0;
                float blue = config["background"].hasKey("b") ? static_cast<float>(config["background"]["b"]) : 0;
                float alpha = config["background"].hasKey("a") ? static_cast<float>(config["background"]["a"]) : 255;

                color = engine::math::ColorRGBA(red, green, blue, alpha);
            }

            r.addSystem<>(graphic::systems::ClearScreenSystem(graphics, color));
        });

        factory.bindSystem("RectRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, engine::components::Rectangle, engine::components::Scale>(graphic::systems::RectRenderingSystem(graphics));
        });

        factory.bindSystem("SpriteRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, graphic::components::Animation, engine::components::Rectangle, engine::components::Scale, graphic::components::Rotation>(
                graphic::systems::SpriteRenderingSystem(graphics));
        });

        factory.bindSystem("TextRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, engine::components::Text>(graphic::systems::TextRenderingSystem(graphics));
        });

        factory.bindSystem("CameraEndSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<graphic::components::Camera>(graphic::systems::CameraEndSystem(graphics));
        });

        factory.bindSystem("DrawingEndSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<>(graphic::systems::DrawingEndSystem(graphics));
        });

        factory.bindSystem("TextInputSystem", [input, isAzerty](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<graphic::components::TextInput, engine::components::Text, engine::components::Position, engine::components::Rectangle, graphic::components::Hoverable,
                        graphic::components::Focusable>(graphic::systems::TextInputSystem(input, isAzerty));
        });

        factory.bindSystem("HighlightRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, engine::components::Rectangle, graphic::components::Highlight, graphic::components::Hoverable, graphic::components::Focusable>(
                graphic::systems::HighlightRenderingSystem(graphics));
        });
    }
}
