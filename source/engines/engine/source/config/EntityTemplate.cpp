/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** EntityTemplate
*/

#include "config/EntityTemplate.hpp"

namespace engine::config
{
    auto operator<<(std::ostream &os, const EntityTemplate &tpl) -> std::ostream &
    {
        os << "EntityTemplate: {\n";
        for (const auto &[compName, compData] : tpl.getComponentsData()) {
            os << "  " << compName << ": " << compData << "\n";
        }
        os << "}";
        return os;
    }

    auto EntityTemplate::getComponentsData(void) const -> const std::unordered_map<std::string, engine::config::JsonObject> &
    {
        return this->_componentsData;
    }

    auto EntityTemplate::setComponentsData(const std::unordered_map<std::string, engine::config::JsonObject> &newData) -> void
    {
        this->_componentsData = newData;
    }

    auto EntityTemplate::addComponentData(const std::string &compName, const engine::config::JsonObject &compData) -> void
    {
        this->_componentsData[compName] = compData;
    }
}
