/*
** EPITECH PROJECT, 2026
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

    auto Registry::killEntity(const Entity &e) -> void
    {
        for (auto &eraseFunction : this->_erasers) {
            eraseFunction(e);
        }
        this->_freeIds.push_back(static_cast<std::size_t>(e));
    }

    auto Registry::killEntities(void) -> void
    {
        for (std::size_t i = 1; i < this->_nextId; i++) {
            this->killEntity(Entity(i));
        }

        this->_freeIds.clear();
        this->_nextId = 1;
    }

    auto Registry::getEntity(std::size_t index) const -> Entity
    {
        return Entity(index);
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

    auto Registry::isValidEntity(std::size_t id) const -> bool
    {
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

    auto Registry::isValidEntity(uint32_t id) const -> bool
    {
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
