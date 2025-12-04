/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Registry
*/

#include "ecs/Registry.hpp"

namespace engine::ecs
{
    auto Registry::spawnEntity(void) -> Entity
    {
        if (!this->_freeIds.empty()) {
            auto id = this->_freeIds.back();

            this->_freeIds.pop_back();
            return Entity(id);
        }
        return Entity(this->_nextId++);
    }

    void Registry::killEntity(const Entity &e)
    {
        for (auto &eraseFunction : this->_erasers) {
            eraseFunction(e);
        }
        this->_freeIds.push_back(static_cast<std::size_t>(e));
    }

    void Registry::runSystems(void)
    {
        for (auto &s : this->_systems) {
            s();
        }
    }
}
