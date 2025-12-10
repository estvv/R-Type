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

    void InputSystem::operator()([[maybe_unused]] Registry &r, engine::ecs::SparseArray<Controllable> &ctrls)
    {
        bool hasControllable = false;

        for (auto &&[_, ctrl] : engine::ecs::Zipper(ctrls)) {
            if (!ctrl.isFrozen()) {
                hasControllable = true;

                break;
            }
        }

        if (!hasControllable) {
            return;
        }

        for (const auto &[key, actionName] : this->_keybinds) {
            if (this->_input->isKeyDown(key)) {
                if (this->_callbacks.find(actionName) != this->_callbacks.end()) {
                    this->_callbacks[actionName]();
                }
            }
        }
    }

    auto InputSystem::bindKey(engine::enums::Key key, std::string action) -> void
    {
        this->_keybinds[key] = std::move(action);
    }

    auto InputSystem::bindAction(const std::string &action, std::function<void()> callback) -> void
    {
        this->_callbacks[action] = std::move(callback);
    }
}
