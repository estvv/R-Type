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
        _engine(std::move(engine)), _componentFactory(std::make_unique<engine::managers::ComponentFactory>()), _systemFactory(std::make_unique<engine::managers::SystemFactory>())
    {
        this->_componentFactory->bindComponent(
            "ref",
            [](engine::ecs::Registry &) -> void {
            },
            [this](engine::managers::EntityBuilder &builder, const engine::config::JsonObject &config) -> void {
                this->_applyTemplate(builder, this->getTemplateName(static_cast<int>(config)));
            });
    }

    auto GameEngine::getEngine(void) -> std::shared_ptr<engine::core::Engine>
    {
        return this->_engine;
    }

    auto GameEngine::getComponentFactory(void) -> engine::managers::ComponentFactory &
    {
        return *(this->_componentFactory);
    }

    auto GameEngine::getSystemFactory(void) -> engine::managers::SystemFactory &
    {
        return *(this->_systemFactory);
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
                    return static_cast<uint8_t>(components.at("type")["ref"]);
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

    auto GameEngine::fetchComponents(const engine::config::JsonObject &config, const std::string &key) -> void
    {
        try {
            auto requirements = engine::config::Parser::fetchComponents(config, key);

            this->_componentFactory->registerFromConfig(this->_engine->getRegistry(), requirements);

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
            this->_componentFactory->attachComponent(builder, compName, compData);
        }

        return entity;
    }

    auto GameEngine::killEntity(engine::ecs::Entity entity) -> void
    {
        this->_engine->getRegistry().killEntity(entity);
    }

    auto GameEngine::spawnStartupEntitiesFromConfig(const engine::config::JsonObject &config) -> void
    {
        if (!config.hasKey("startup")) {
            engine::logger::Logger::warn("No 'startup' section found in config.");
            return;
        }

        for (auto &spawnData : config["startup"].getArray()) {
            if (!spawnData.hasKey("ref")) {
                continue;
            }

            engine::logger::Logger::info("Spawning entity from template ref: " + std::to_string(static_cast<int>(spawnData["ref"])));

            auto entity = this->spawnEntity(this->getTemplateName(static_cast<int>(spawnData["ref"])));
            engine::managers::EntityBuilder builder(this->_engine->getRegistry(), entity);

            for (const auto &compName : spawnData.getKeys()) {
                if (compName == "ref" || compName == "type") {
                    continue;
                }

                this->_componentFactory->attachComponent(builder, compName, spawnData[compName]);
            }
        }
    }

    auto GameEngine::registerSystemsFromConfig(const engine::config::JsonObject &config) -> void
    {
        auto gameConfigPath = (std::string)(config["game"]);
        engine::config::JsonObject gameConfig(gameConfigPath);
        auto gameSystems = engine::config::Parser::fetchSystems(gameConfigPath);

        this->_systemFactory->addSystemsFromConfig(this->_engine->getEventManager(), this->_engine->getRegistry(), gameSystems, gameConfig);

        auto systems = engine::config::Parser::fetchSystems(config);

        this->_systemFactory->addSystemsFromConfig(this->_engine->getEventManager(), this->_engine->getRegistry(), systems, config);
    }

    auto GameEngine::_applyTemplate(engine::managers::EntityBuilder &builder, const std::string &templateName) -> void
    {
        if (this->_templates.find(templateName) == this->_templates.end()) {
            engine::logger::Logger::warn("Unknown template: " + templateName);
            return;
        }

        const auto &tpl = this->_templates.at(templateName);

        for (const auto &[compName, compConfig] : tpl.getComponentsData()) {
            this->_componentFactory->attachComponent(builder, compName, compConfig);
        }
    }
}
