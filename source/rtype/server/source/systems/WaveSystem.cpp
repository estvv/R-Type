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
                uint16_t spawnY = static_cast<uint16_t>(spawnEntry["position"]["y"]);

                if (spawnX >= currentX && spawnX < spawnLine) {
                    uint32_t networkId = server::logic::getNextNetworkId();

                    this->_spawned[index] = true;
                    this->_eventManager->publish<rtype::events::EntitySpawnEvent>({rtype::enums::EventOrigin::LOCAL, networkId, static_cast<uint8_t>(spawnEntry["ref"])});
                    this->_eventManager->publish<rtype::events::EntityUpdatePositionEvent>({rtype::enums::EventOrigin::LOCAL, networkId, spawnX, spawnY});

                    try {
                        int8_t velX = static_cast<int8_t>(spawnEntry["velocity"]["x"]);
                        int8_t velY = static_cast<int8_t>(spawnEntry["velocity"]["y"]);

                        this->_eventManager->publish<rtype::events::EntityUpdateVelocityEvent>({rtype::enums::EventOrigin::LOCAL, networkId, velX, velY});

                    } catch (const std::exception &) {
                    }
                }
                index++;
            }
        }
    }
}
