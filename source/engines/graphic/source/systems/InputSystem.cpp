/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InputSystem
*/

#include "systems/InputSystem.hpp"

namespace graphic::systems
{
    InputSystem::InputSystem(std::shared_ptr<graphic::library::IInput> input, std::shared_ptr<engine::managers::EventManager> eventManager) :
        _input(std::move(input)), _eventManager(std::move(eventManager))
    {
    }

    auto InputSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<rtype::components::Controllable> &ctrls, engine::ecs::SparseArray<game::components::NetworkID> &netIds) -> void
    {
        for (auto &&[i, ctrl, netId] : engine::ecs::Zipper(ctrls, netIds)) {
            if (ctrl.isFrozen()) {
                continue;
            }

            for (const auto &[key, action] : this->_keybinds) {
                if (this->_input->isKeyDown(key)) {
                    this->_eventManager->publish(rtype::events::InputEvent(rtype::events::EventOrigin::LOCAL, netId.getID(), static_cast<rtype::enums::GameAction>(action)));
                }
            }
        }
    }

    auto InputSystem::bindKey(engine::enums::Key key, unsigned int action) -> void
    {
        this->_keybinds[key] = action;
    }

    auto InputSystem::bindAction(unsigned int action, std::function<void()> callback) -> void
    {
        this->_callbacks[action] = std::move(callback);
    }
}
