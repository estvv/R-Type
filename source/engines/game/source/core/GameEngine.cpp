/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameEngine
*/

#include "core/GameEngine.hpp"

namespace game::core
{
    GameEngine::GameEngine(std::shared_ptr<engine::core::Engine> engine) :
        _engine(std::move(engine)), _factory(std::make_unique<engine::managers::ComponentFactory>())
    {
        this->_factory->bindComponent(
            "ref",
            [](engine::ecs::Registry &) -> void {
            },
            [this](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                this->applyTemplate(builder, this->getTemplateName(static_cast<int>(config)));
            });
    }

    auto GameEngine::getEngine(void) -> std::shared_ptr<engine::core::Engine>
    {
        return this->_engine;
    }

    auto GameEngine::getFactory(void) -> engine::managers::ComponentFactory &
    {
        return *(this->_factory);
    }

    auto GameEngine::getTemplateName(int id) const -> std::string
    {
        for (const auto &[name, tpl] : this->_templates) {
            const auto &components = tpl.getComponentsData();

            if (components.find("type") != components.end()) {
                try {
                    int typeId = (int)components.at("type")["ref"];

                    if (typeId == id) {
                        return name;
                    }
                } catch (const std::exception &e) {
                    engine::logger::Logger::warn("Template " + name + " has invalid type id format: " + e.what());
                    continue;
                }
            }
        }

        throw std::runtime_error("No template found for Entity ID: " + std::to_string(id));
    }

    auto GameEngine::getTemplateId(const std::string &name) const -> uint8_t
    {
        if (this->_templates.find(name) != this->_templates.end()) {
            const auto &components = this->_templates.at(name).getComponentsData();

            if (components.find("type") != components.end()) {
                try {
                    return (uint8_t)components.at("type")["ref"];
                } catch (const std::exception &e) {
                    engine::logger::Logger::warn("Template " + name + " has invalid type id format: " + e.what());
                }
            }
        }
        throw std::runtime_error("Template ID not found for name: " + name);
    }

    auto GameEngine::update(void) -> void
    {
        this->_engine->update();
    }

    auto GameEngine::fetchComponents(const engine::config::JsonObject &config) -> void
    {
        try {
            auto requirements = engine::config::Parser::fetchRequirements(config);

            this->_factory->registerFromConfig(this->_engine->getRegistry(), requirements);

        } catch (const std::exception &e) {
            engine::logger::Logger::error("GameEngine Config Error: " + std::string(e.what()));
        }
    }

    auto GameEngine::addTemplates(const std::unordered_map<std::string, engine::config::EntityTemplate> &templates) -> void
    {
        for (const auto &[name, tpl] : templates) {
            if (this->_templates.find(name) != this->_templates.end()) {
                engine::logger::Logger::debug("Merging template: " + name);
                for (const auto &[compName, compData] : tpl.getComponentsData()) {
                    this->_templates[name].addComponentData(compName, compData);
                    engine::logger::Logger::debug("-> Updated component: " + compName + " with data: \n" + engine::logger::toString(compData));
                }

            } else {
                this->_templates[name] = tpl;
                engine::logger::Logger::debug("New template added: " + name);
            }
        }
    }

    auto GameEngine::spawnEntity(const std::string &templateName) -> engine::ecs::Entity
    {
        if (this->_templates.find(templateName) == this->_templates.end()) {
            engine::logger::Logger::warn("Unknown template: " + templateName);
            return this->_engine->getRegistry().spawnEntity();
        }

        auto entity = this->_engine->getRegistry().spawnEntity();

        engine::managers::EntityBuilder builder(this->_engine->getRegistry(), entity);

        const auto &tpl = this->_templates.at(templateName);

        for (const auto &[compName, compData] : tpl.getComponentsData()) {
            this->_factory->attachComponent(builder, compName, compData);
        }

        return entity;
    }

    auto GameEngine::killEntity(engine::ecs::Entity entity) -> void
    {
        this->_engine->getRegistry().killEntity(entity);
    }

    auto GameEngine::spawnEntitiesFromConfig(const engine::config::JsonObject &config) -> void
    {
        auto spawnObjects = engine::config::Parser::parseSpawns(config);

        for (const auto &spawnData : spawnObjects) {
            engine::ecs::Entity entity = this->_engine->getRegistry().spawnEntity();
            engine::managers::EntityBuilder builder(this->_engine->getRegistry(), entity);

            for (const auto &key : spawnData.getKeys()) {
                this->_factory->attachComponent(builder, key, spawnData[key]);
            }
        }
    }

    auto GameEngine::applyTemplate(engine::managers::EntityBuilder &builder, const std::string &templateName) -> void
    {
        if (this->_templates.find(templateName) == this->_templates.end()) {
            engine::logger::Logger::warn("Unknown template: " + templateName);
            return;
        }

        const auto &tpl = this->_templates.at(templateName);

        for (const auto &[compName, compConfig] : tpl.getComponentsData()) {
            this->_factory->attachComponent(builder, compName, compConfig);
        }
    }
}
