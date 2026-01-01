/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ClientBinder
*/

#include "managers/ClientBinder.hpp"

namespace client::managers
{
    auto bindClientComponents(engine::managers::ComponentFactory &factory) -> void
    {
        engine::managers::bindEngineComponents(factory);
        graphic::managers::bindGraphicComponents(factory);
        rtype::managers::bindRTypeComponents(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Client", MY_YELLOW) + " Components");
    }

    auto bindClientSystems(engine::managers::SystemFactory &factory, const std::shared_ptr<graphic::library::IRender> &graphics, const std::shared_ptr<graphic::library::IInput> &input,
                           const engine::config::JsonObject &clientConfig) -> void
    {
        engine::managers::bindEngineSystems(factory);
        graphic::managers::bindGraphicSystems(factory, graphics, input, clientConfig.hasKey("keyboard") && static_cast<std::string>(clientConfig["keyboard"]) == "AZERTY");
        rtype::managers::bindRTypeSystems(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Client", MY_YELLOW) + " Systems");
        factory.bindComponent(
            "animator",
            [](engine::ecs::Registry &r) -> void {
                r.registerComponent<rtype::components::Animation>();
            },
            [](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                int frameWidth = (int)config["frameWidth"];
                int frameHeight = (int)config["frameHeight"];
                int offsetX = (int)config["offsetX"];
                int offsetY = (int)config["offsetY"];
                const auto &animConfig = config["IDLE"]["animation"];
                int nbFrame = (int)animConfig["frames"];
                float duration = (float)animConfig["duration"];
                float speed = (float)nbFrame / duration;
                bool loop = (bool)config["IDLE"]["loop"];

                builder.with<rtype::components::Animation>(frameWidth, frameHeight, nbFrame, speed, loop, offsetX, offsetY);
            });

        factory.bindSystem("GameInteractionSystem", [input, clientConfig](const auto &e, engine::ecs::Registry &r, const auto &) -> void {
            client::systems::GameInteractionSystem gameInteractionSystem(input, e);

            for (const auto &actionStr : clientConfig["keybinds"].getKeys()) {
                std::string keyStr = static_cast<std::string>(clientConfig["keybinds"][actionStr]);

                if (STRING_TO_ACTION.find(actionStr) == STRING_TO_ACTION.end() || STRING_TO_KEY.find(keyStr) == STRING_TO_KEY.end()) {
                    engine::logger::Logger::warn("Invalid keybind: " + actionStr + " -> " + keyStr);
                    continue;
                }

                auto action = STRING_TO_ACTION.at(actionStr);
                auto key = STRING_TO_KEY.at(keyStr);

                gameInteractionSystem.bindKey(key, static_cast<uint8_t>(action), ACTION_TRIGGER_TYPE.contains(action) && ACTION_TRIGGER_TYPE.at(action));

                engine::logger::Logger::debug("Keybind loaded: " + actionStr + " (" + keyStr + ")");
            }

            r.addSystem<rtype::components::Controllable, game::components::NetworkID>(gameInteractionSystem);
        });

        factory.bindSystem("MenuInteractionSystem", [input](const auto &e, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, graphic::components::Clickable, engine::components::Rectangle>(client::systems::MenuInteractionSystem(input, e));
        });

        factory.bindSystem("HitboxRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<engine::components::Position, engine::components::Rectangle, rtype::components::Hitbox, engine::components::Scale>(client::systems::HitboxRenderingSystem(graphics));
        });
    }
}
