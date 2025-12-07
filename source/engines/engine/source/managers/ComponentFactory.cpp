/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** ComponentFactory
*/

#include "managers/ComponentFactory.hpp"

namespace engine::managers
{
    auto ComponentFactory::bindComponent(const std::string &name, RegisterCallback regFunc, BuildCallback buildFunc) -> void
    {
        this->_builders[name]      = std::move(buildFunc);
        this->_registryFuncs[name] = std::move(regFunc);
    }

    auto ComponentFactory::registerFromConfig(engine::ecs::Registry &r, const std::vector<std::string> &componentList) -> void
    {
        for (const auto &name : componentList) {
            if (this->_registryFuncs.count(name) != 0) {
                this->_registryFuncs[name](r);
                engine::logger::Logger::debug("Component registered: " + name);
            } else {
                engine::logger::Logger::warn("Unknown component in config: " + name);
            }
        }
    }

    auto ComponentFactory::attachComponent(engine::managers::EntityBuilder &builder, const std::string &name, const engine::config::JsonObject &data) -> void
    {
        if (this->_builders.count(name) != 0) {
            try {
                this->_builders[name](builder, data);
            } catch (const std::exception &e) {
                engine::logger::Logger::error("Failed to build component '" + name + "': " + std::string(e.what()));
            }
        } else {
            engine::logger::Logger::warn("No builder found for component: " + name);
        }
    }
}
