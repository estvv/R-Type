/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** EntityTemplate
*/

#include "config/EntityTemplate.hpp"

namespace engine::config
{
    EntityTemplate::EntityTemplate() :
        id(-1), componentsData()
    {
    }

    auto EntityTemplate::getID(void) const -> int
    {
        return this->id;
    }

    auto EntityTemplate::getComponentsData(void) const -> const std::unordered_map<std::string, engine::config::JsonObject> &
    {
        return this->componentsData;
    }

    auto EntityTemplate::setID(int newID) -> void
    {
        this->id = newID;
    }

    auto EntityTemplate::setComponentsData(const std::unordered_map<std::string, engine::config::JsonObject> &newData) -> void
    {
        this->componentsData = newData;
    }

    auto EntityTemplate::addComponentData(const std::string &compName, const engine::config::JsonObject &compData) -> void
    {
        this->componentsData[compName] = compData;
    }
}
