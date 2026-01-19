/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** SystemFactory
*/

#include "managers/SystemFactory.hpp"

namespace engine::managers
{
    auto SystemFactory::bindSystem(const std::string &name, SystemCreator creator) -> void
    {
        this->_creators[name] = std::move(creator);
    }

    auto SystemFactory::addSystemsFromConfig(const std::shared_ptr<managers::EventManager> &eventManager, engine::ecs::Registry &r, const std::vector<std::string> &systemList,
                                             const engine::config::JsonObject &config) -> void
    {
        for (const auto &name : systemList) {
            if (this->_creators.count(name) != 0) {
                this->_creators[name](eventManager, r, config);
                engine::logger::Logger::debug("System activated from config: " + name);
            } else {
                engine::logger::Logger::warn("Unknown system in config: " + name);
            }
        }
    }

    auto SystemFactory::addSystemFromConfig(const std::shared_ptr<managers::EventManager> &eventManager, engine::ecs::Registry &r, const std::string &system, const engine::config::JsonObject &config)
        -> void
    {
        if (this->_creators.count(system) != 0) {
            this->_creators[system](eventManager, r, config);
            engine::logger::Logger::debug("System activated from config: " + system);
        } else {
            engine::logger::Logger::warn("Unknown system in config: " + system);
        }
    }
}
