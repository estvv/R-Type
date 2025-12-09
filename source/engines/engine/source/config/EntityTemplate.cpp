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
        _id(-1)
    {
    }

    auto EntityTemplate::getID(void) const -> int
    {
        return this->_id;
    }

    auto EntityTemplate::getComponentsData(void) const -> const std::unordered_map<std::string, engine::config::JsonObject> &
    {
        return this->_componentsData;
    }

    auto EntityTemplate::setID(int newID) -> void
    {
        this->_id = newID;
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
