/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** SceneManager
*/

#include "managers/SceneManager.hpp"

namespace client::managers
{
    SceneManager::SceneManager(const std::shared_ptr<game::core::GameEngine> &engine) :
        _engine(engine)
    {
    }

    auto SceneManager::init(const engine::config::JsonObject &config) -> void
    {
        this->_engine->fetchComponents(config["game"]);
        this->_engine->addTemplates(engine::config::Parser::loadTemplates(config["game"]));

        this->_engine->fetchComponents(config);
        this->_engine->addTemplates(engine::config::Parser::loadTemplates(config));

        for (const auto &sceneName : config["scenes"]) {
            this->_scenePaths[static_cast<int>(sceneName.second["id"])] = {(std::string)(sceneName.second["name"]), (std::string)(sceneName.second["path"])};
        }
    }

    void SceneManager::changeScene(int sceneId)
    {
        engine::logger::Logger::info("Changing to scene: " + std::to_string(sceneId));

        std::string path = std::get<1>(this->_scenePaths[sceneId]);
        engine::config::JsonObject sceneConfig(path);

        this->_engine->fetchComponents(sceneConfig);
        this->_engine->addTemplates(engine::config::Parser::loadTemplates(sceneConfig));
        this->_engine->spawnEntitiesFromConfig(sceneConfig);
    }
}
