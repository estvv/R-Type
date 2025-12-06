/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** GameEngine
*/

#include "core/GameEngine.hpp"

namespace game::core
{
    GameEngine::GameEngine(std::shared_ptr<engine::core::Engine> _engine) :
        _engine(_engine),
        _factory(std::make_unique<engine::managers::ComponentFactory>())
    {
    }

    auto GameEngine::getEngine() -> std::shared_ptr<engine::core::Engine>
    {
        return this->_engine;
    }

    auto GameEngine::getFactory() -> engine::managers::ComponentFactory &
    {
        return *(this->_factory);
    }

    template <typename... Comps, typename Func>
    auto GameEngine::addSystem(Func&& system) -> void
    {
        this->_engine->addSystem<Comps...>(std::forward<Func>(system));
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

    auto GameEngine::spawnEntity(const std::string &templateName) -> engine::ecs::Entity
    {
        if (this->_templates.find(templateName) == this->_templates.end()) {
            engine::logger::Logger::warn("Unknown template: " + templateName);
            return this->_engine->getRegistry().spawnEntity();
        }

        auto entity = this->_engine->getRegistry().spawnEntity();
        engine::managers::EntityBuilder builder(this->_engine->getRegistry(), entity);

        const auto &tpl = this->_templates.at(templateName);

        for (const auto &[compName, compData] : tpl.componentsData) {
            this->_factory->attachComponent(builder, compName, compData);
        }

        return entity;
    }
}
