/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Parser
*/

#include "config/Parser.hpp"

namespace engine::config
{
    auto Parser::fetchComponents(const JsonObject &config) -> std::vector<std::string>
    {
        std::set<std::string> requirements;

        try {
            auto entities = config["entities"];
            auto entityNames = entities.getKeys();

            for (const auto &name : entityNames) {
                auto entityData = entities[name];
                auto componentKeys = entityData.getKeys();

                for (const auto &compKey : componentKeys) {
                    requirements.insert(compKey);
                }
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not fetch components: " + std::string(e.what()));
        }

        return {requirements.begin(), requirements.end()};
    }

    auto Parser::fetchSystems(const JsonObject &config) -> std::vector<std::string>
    {
        std::set<std::string> requirements;

        try {
            auto systems = config["systems"];
            auto systemNames = systems.getKeys();

            for (const auto &name : systemNames) {
                engine::logger::Logger::debug("Required system: " + name);
                requirements.insert(name);
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not fetch systems: " + std::string(e.what()));
        }

        return {requirements.begin(), requirements.end()};
    }

    auto Parser::loadTemplates(const JsonObject &config) -> std::unordered_map<std::string, EntityTemplate>
    {
        std::unordered_map<std::string, EntityTemplate> templates;

        try {
            auto entitiesMap = config["entities"];
            auto templateNames = entitiesMap.getKeys();

            for (const auto &templateName : templateNames) {
                EntityTemplate tpl;

                for (const auto &key : entitiesMap[templateName].getKeys()) {
                    tpl.addComponentData(key, entitiesMap[templateName][key]);
                }

                templates[templateName] = tpl;
                engine::logger::Logger::debug("Template loaded: " + templateName);
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not load templates: " + std::string(e.what()));
        }

        return templates;
    }

    auto Parser::parseSpawns(const JsonObject &config) -> std::vector<JsonObject>
    {
        try {
            auto spawnList = config["spawns"];

            return spawnList.getArray();
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not parse spawns: " + std::string(e.what()));
            return {};
        }
    }

    auto Parser::parseMap(const JsonObject &config, const std::string &key) -> std::unordered_map<std::string, std::string>
    {
        std::unordered_map<std::string, std::string> result;

        try {
            auto object = config[key];
            auto keys = object.getKeys();

            for (const auto &k : keys) {
                result[k] = static_cast<std::string>(object[k]["path"]);
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Parser map error: " + std::string(e.what()));
        }

        return result;
    }
}
