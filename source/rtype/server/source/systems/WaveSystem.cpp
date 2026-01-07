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

        for (auto it = this->_spawnsConfig["level_data"].getArray().begin(); it != this->_spawnsConfig["level_data"].getArray().end(); it++) {
            count++;
        }
        this->_spawned.resize(count, false);
    }

    auto WaveSystem::operator()(engine::ecs::Registry &r) -> void
    {
        auto &scrolls = r.getComponents<engine::components::Scroll>();
        auto &viewports = r.getComponents<engine::components::Viewport>();

        for (auto &&[_, scroll, viewport] : engine::ecs::Zipper(scrolls, viewports)) {
            float currentX = scroll.getOffset();
            float viewWidth = viewport.getWidth();
            float spawnLine = currentX + viewWidth;
            std::size_t index = 0;

            for (const auto &spawnEntry : this->_spawnsConfig["level_data"].getArray()) {
                if (index >= this->_spawned.size() || this->_spawned[index]) {
                    index++;
                    continue;
                }

                uint16_t spawnX = static_cast<uint16_t>(spawnEntry["position"]["x"]);

                if (spawnX >= currentX && spawnX < spawnLine) {
                    server::logic::spawnNetworkEntity(this->_eventManager, spawnEntry);
                }
                index++;
            }
        }
    }
}
