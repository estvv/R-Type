/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#pragma once

#include "config/Parser.hpp"
#include "core/Engine.hpp"
#include "managers/ComponentFactory.hpp"
#include "managers/SystemFactory.hpp"

namespace game::core
{
    class GameEngine
    {
        public:
            /**
             * @brief Construct a new Game Engine object
             *
             * @param engine Shared pointer to the underlying engine
             */
            GameEngine(std::shared_ptr<engine::core::Engine> engine = std::make_shared<engine::core::Engine>());

            /**
             * @brief Destroy the Game Engine object
             */
            ~GameEngine() = default;

            /**
             * @brief Get the Engine object
             *
             * @return Shared pointer to the underlying engine
             */
            auto getEngine(void) -> std::shared_ptr<engine::core::Engine>;

            /**
             * @brief Get the Component Factory object
             *
             * @return Reference to the component factory
             */
            auto getComponentFactory(void) -> engine::managers::ComponentFactory &;

            /**
             * @brief Get the System Factory object
             *
             * @return Reference to the system factory
             */
            auto getSystemFactory(void) -> engine::managers::SystemFactory &;

            /**
             * @brief Get the template name by its ID
             *
             * @param id ID of the template
             * @return Name of the template
             */
            auto getTemplateName(int id) const -> std::string;

            /**
             * @brief Get the template ID by its name
             *
             * @param name Name of the template
             * @return ID of the template
             */
            auto getTemplateId(const std::string &name) const -> uint8_t;

            /**
             * @brief Add a system to the engine
             *
             * @tparam Comps Component types
             * @tparam Func Function type
             * @param system The system function
             * @param isGlobal Whether the system is global
             */
            template <typename... Comps, typename Func>
            auto addSystem(Func &&system, bool isGlobal) -> void;

            /**
             * @brief Add a system to the engine
             *
             * @tparam Comps Component types
             * @tparam Func Function type
             * @param system The system function
             * @param isGlobal Whether the system is global
             */
            template <typename... Comps, typename Func>
            auto addSystem(const Func &system, bool isGlobal) -> void;

            /**
             * @brief Fetch and register components from configuration
             *
             * @param config Configuration JSON object
             */
            auto fetchComponents(const engine::config::JsonObject &config, const std::string &key = "entities") -> void;

            /**
             * @brief Add entity templates to the engine
             *
             * @param templates Map of template names to EntityTemplate objects
             */
            auto addTemplates(const std::unordered_map<std::string, engine::config::EntityTemplate> &templates) -> void;

            /**
             * @brief Spawn an entity based on a template
             *
             * @param templateName Name of the template
             * @return The spawned entity
             */
            auto spawnEntity(const std::string &templateName) -> engine::ecs::Entity;

            /**
             * @brief Destroy an entity
             *
             * @param entity The entity to destroy
             */
            auto killEntity(engine::ecs::Entity entity) -> void;

            /**
             * @brief Spawn entities from configuration
             *
             * @param config Configuration JSON object
             */
            auto spawnStartupEntitiesFromConfig(const engine::config::JsonObject &config) -> void;

            /**
             * @brief Spawn a single entity from configuration
             *
             * @param config Configuration JSON object for the entity
             */
            auto spawnEntityFromConfig(const engine::config::JsonObject &config) -> void;

            /**
             * @brief Register systems from configuration
             *
             * @param config Configuration JSON object
             */
            auto registerSystemsFromConfig(const engine::config::JsonObject &config) -> void;

            /**
             * @brief Update the game engine
             */
            auto update(void) -> void;

        private:
            /**
             * @brief Apply a template to an entity builder
             *
             * @param builder The entity builder
             * @param templateName Name of the template
             */
            auto _applyTemplate(engine::managers::EntityBuilder &builder, const std::string &templateName) -> void;

            /**
             * @brief Shared pointer to the underlying engine
             */
            std::shared_ptr<engine::core::Engine> _engine;

            /**
             * @brief Unique pointer to the component factory
             */
            std::unique_ptr<engine::managers::ComponentFactory> _componentFactory;

            /**
             * @brief Unique pointer to the system factory
             */
            std::unique_ptr<engine::managers::SystemFactory> _systemFactory;

            /**
             * @brief Map of entity templates
             */
            std::unordered_map<std::string, engine::config::EntityTemplate> _templates;
    };
}

#include "core/GameEngine.tpp"
