/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** Parser
*/

#include "config/Parser.hpp"

namespace engine::config
{
    auto Parser::fetchComponents(const JsonObject &config, const std::string &key) -> std::vector<std::string>
    {
        std::set<std::string> requirements;

        try {
            auto entities = config[key];

            for (const auto &entityData : entities.getArray()) {
                auto componentKeys = entityData.getKeys();

                for (const auto &compKey : componentKeys) {
                    requirements.insert(compKey);
                }
            }

            for (const auto &name : entities.getKeys()) {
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
        std::vector<std::string> requirements;

        try {
            auto systemsArray = config["systems"].getArray();

            for (const auto &sys : systemsArray) {
                requirements.push_back(static_cast<std::string>(sys));
            }
        } catch (const std::exception &e) {
            engine::logger::Logger::warn("Could not fetch systems: " + std::string(e.what()));
        }
        return requirements;
    }

    auto Parser::loadTemplates(const JsonObject &config, const std::string &key) -> std::unordered_map<std::string, EntityTemplate>
    {
        std::unordered_map<std::string, EntityTemplate> templates;

        try {
            auto entitiesMap = config[key];
            auto templateNames = entitiesMap.getKeys();

            for (const auto &templateName : templateNames) {
                EntityTemplate tpl;

                for (const auto &componentKey : entitiesMap[templateName].getKeys()) {
                    tpl.addComponentData(componentKey, entitiesMap[templateName][componentKey]);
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
            auto spawnList = config["local-spawns"];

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
