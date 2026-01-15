/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** SceneManager
*/

#include "managers/SceneManager.hpp"

namespace rtype::managers
{
    SceneManager::SceneManager(const std::shared_ptr<game::core::GameEngine> &engine) :
        _engine(engine)
    {
    }

    auto SceneManager::getScenePath(int sceneId) const -> std::tuple<std::string, std::string>
    {
        if (this->_scenePaths.find(sceneId) != this->_scenePaths.end()) {
            return this->_scenePaths.at(sceneId);
        }
        return {"", ""};
    }

    auto SceneManager::init(const engine::config::JsonObject &config) -> void
    {
        engine::config::JsonObject rtypeSideConfig((std::string)(config["game"]));
        engine::config::JsonObject rtypeConfig((std::string)(rtypeSideConfig["game"]));

        this->_engine->fetchComponents(rtypeConfig);
        this->_engine->addTemplates(engine::config::Parser::loadTemplates(rtypeConfig));

        this->_engine->fetchComponents(rtypeSideConfig);
        this->_engine->addTemplates(engine::config::Parser::loadTemplates(rtypeSideConfig));

        for (const auto &sceneName : config["scenes"]) {
            this->_scenePaths[static_cast<int>(sceneName.second["id"])] = {(std::string)(sceneName.first), (std::string)(sceneName.second["path"])};
        }
    }

    auto SceneManager::changeScene(int sceneId, bool isClient) -> void
    {
        this->_engine->getEngine()->getRegistry().killEntities();
        this->_engine->getEngine()->getRegistry().removeSystems();

        std::string path = std::get<1>(this->_scenePaths[sceneId]);
        engine::config::JsonObject sceneConfig(path);

        engine::logger::Logger::info("Changing to scene: " + std::to_string(sceneId));

        std::string gameConfigPath = static_cast<std::string>(sceneConfig["game"]);
        engine::logger::Logger::info("Loading scene from: " + gameConfigPath);

        engine::config::JsonObject gameConfig(gameConfigPath);

        this->_engine->fetchComponents(gameConfig, "entities");
        this->_engine->addTemplates(engine::config::Parser::loadTemplates(gameConfig));

        engine::logger::Logger::info("Loading scene from: " + path);

        this->_engine->fetchComponents(sceneConfig, "startup");

        this->_engine->registerSystemsFromConfig(sceneConfig);
        if (isClient) {
            this->_engine->spawnStartupEntitiesFromConfig(sceneConfig);
        }
    }
}
