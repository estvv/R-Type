/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** WaveSystem
*/

#include "systems/WaveSystem.hpp"

namespace server::systems
{
    WaveSystem::WaveSystem(const std::shared_ptr<engine::managers::EventManager> &eventManager, const engine::config::JsonObject &spawnsConfig) :
        _eventManager(eventManager), _spawnsConfig(spawnsConfig)
    {
        std::size_t count = 0;

        auto levelDataArray = this->_spawnsConfig["entities"].getArray();

        for (auto it = levelDataArray.begin(); it != levelDataArray.end(); it++) {
            count++;
        }
        this->_spawned.resize(count, false);
    }

    auto WaveSystem::operator()(engine::ecs::Registry &r) -> void
    {
        auto &scrolls = r.getComponents<engine::components::Scroll>();
        auto &viewports = r.getComponents<engine::components::Viewport>();
        auto levelDataArray = this->_spawnsConfig["entities"].getArray();

        std::vector<std::size_t> spawnsToProcess;

        for (auto &&[_, scroll, viewport] : engine::ecs::Zipper(scrolls, viewports)) {
            float currentX = scroll.getOffset();
            float viewWidth = viewport.getWidth();
            float spawnLine = currentX + viewWidth;

            for (std::size_t i = 0; i < this->_spawned.size(); i++) {
                if (this->_spawned[i])
                    continue;

                const auto &spawnEntry = levelDataArray[i];
                uint16_t spawnX = static_cast<uint16_t>(spawnEntry["position"]["x"]);

                engine::logger::Logger::debug("WaveSystem: Checking spawn " + std::to_string(i) + " at x=" + std::to_string(spawnX) + " against spawn line " + std::to_string(spawnLine));
                if (static_cast<float>(spawnX) <= spawnLine) {
                    this->_spawned[i] = true;
                    spawnsToProcess.push_back(i);
                }
            }
        }

        for (std::size_t i : spawnsToProcess) {
            server::logic::spawnNetworkEntity(this->_eventManager, levelDataArray[i], server::logic::getNextNetworkId());
        }
    }
}
