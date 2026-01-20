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
                           const engine::config::JsonObject &) -> void
    {
        engine::managers::bindEngineSystems(factory);
        graphic::managers::bindGraphicSystems(factory, graphics);
        rtype::managers::bindRTypeSystems(factory);

        engine::logger::Logger::info("Binding " + engine::logger::Logger::coloring("Client", MY_YELLOW) + " Systems");

        factory.bindSystem("GameInteractionSystem", [input](const auto &e, engine::ecs::Registry &r, const auto &) -> void {
            client::systems::GameInteractionSystem gameInteractionSystem(input, e);
            engine::config::JsonObject config(std::string("config/client-config.json"));

            for (const auto &actionStr : config["keybinds"].getKeys()) {
                std::string keyStr = static_cast<std::string>(config["keybinds"][actionStr]);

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

        factory.bindSystem("TextInputSystem", [input](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            engine::config::JsonObject config(std::string("config/client-config.json"));
            bool isAzerty = config.hasKey("keyboard") && static_cast<std::string>(config["keyboard"]) == "AZERTY";

            r.addSystem<graphic::components::TextInput, engine::components::Text, engine::components::Position, engine::components::Rectangle, graphic::components::Hoverable,
                        graphic::components::Focusable, graphic::components::MenuID>(graphic::systems::TextInputSystem(input, isAzerty));
        });

        factory.bindSystem("HUDRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<rtype::components::Life, engine::components::Text, rtype::components::Type, game::components::NetworkID, rtype::components::Latency>(
                client::systems::HUDRenderingSystem(graphics));
        });

        factory.bindSystem("ScoreboardRenderingSystem", [graphics](const auto &, engine::ecs::Registry &r, const auto &) -> void {
            r.addSystem<rtype::components::PlayerStats, rtype::components::Type>(client::systems::ScoreboardRenderingSystem(graphics));
        });
    }
}
