/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Registry
*/

#include "ecs/Registry.hpp"

namespace engine::ecs
{
    // auto Registry::getEntityFromIndex(std::size_t index) const -> Entity
    // {
    //     if (index >= this->_nextId) {
    //         throw std::exception();
    //     }
    //     return this->_freeIds;
    // }

    auto Registry::spawnEntity(void) -> Entity
    {
        if (!this->_freeIds.empty()) {
            auto id = this->_freeIds.back();

            this->_freeIds.pop_back();
            return Entity(id);
        }
        return Entity(this->_nextId++);
    }

    auto Registry::killEntity(const Entity &e) -> void
    {
        for (auto &eraseFunction : this->_erasers) {
            eraseFunction(e);
        }
        this->_freeIds.push_back(static_cast<std::size_t>(e));
    }

    auto Registry::killEntities(void) -> void
    {
        this->_freeIds.clear();
        this->_nextId = 0;
    }

    auto Registry::isValidEntity(const Entity &e) const -> bool
    {
        std::size_t id = static_cast<std::size_t>(e);

        if (id >= this->_nextId) {
            return false;
        }
        for (const auto &freeId : this->_freeIds) {
            if (freeId == id) {
                return false;
            }
        }
        return true;
    }

    auto Registry::removeSystems(void) -> void
    {
        this->_systems.clear();
    }

    auto Registry::runSystems(void) -> void
    {
        for (auto &s : this->_globalSystems) {
            s();
        }

        for (auto &s : this->_systems) {
            s();
        }
    }
}
