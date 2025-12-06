/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** GameEngine
*/

#pragma once

#include "core/Engine.hpp"
#include "managers/ComponentFactory.hpp"
#include "config/Parser.hpp"

namespace game::core
{
    class GameEngine
    {
        public:
            GameEngine(std::shared_ptr<engine::core::Engine> _engine);

            ~GameEngine() = default;

            auto getEngine(void) -> std::shared_ptr<engine::core::Engine>;

            auto getFactory(void) -> engine::managers::ComponentFactory &;

            template <typename... Comps, typename Func>
            auto addSystem(Func&& system) -> void;

            auto update(void) -> void;

            auto fetchComponents(const engine::config::JsonObject &config) -> void;

            auto spawnEntity(const std::string &templateName) -> engine::ecs::Entity;

        private:
            std::shared_ptr<engine::core::Engine> _engine;

            std::unique_ptr<engine::managers::ComponentFactory> _factory;

            std::unordered_map<std::string, engine::config::EntityTemplate> _templates;
    };
}
