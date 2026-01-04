/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** GameInteractionSystem
*/

#include "systems/game/GameInteractionSystem.hpp"

namespace client::systems
{
    GameInteractionSystem::GameInteractionSystem(const std::shared_ptr<graphic::library::IInput> &input, const std::shared_ptr<engine::managers::EventManager> &eventManager) :
        _input(input), _eventManager(eventManager)
    {
    }

    auto GameInteractionSystem::operator()(engine::ecs::Registry &, engine::ecs::SparseArray<rtype::components::Controllable> &ctrls, engine::ecs::SparseArray<game::components::NetworkID> &netIds)
        -> void
    {
        for (auto &&[i, ctrl, netId] : engine::ecs::Zipper(ctrls, netIds)) {
            if (ctrl.isFrozen()) {
                continue;
            }
            for (const auto &[key, bindData] : this->_keybinds) {
                uint8_t action = bindData.first;
                bool triggerOnPress = bindData.second;

                bool triggered = false;

                if (triggerOnPress) {
                    triggered = this->_input->isKeyPressed(key);
                } else {
                    triggered = this->_input->isKeyDown(key);
                }

                if (this->_input->isKeyReleased(key)) {
                    triggered = false;
                    this->_eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, netId.getID(), rtype::enums::GameAction::IDLE));
                }

                if (triggered) {
                    this->_eventManager->publish(rtype::events::GameClientActionEvent(rtype::enums::EventOrigin::LOCAL, netId.getID(), static_cast<rtype::enums::GameAction>(action)));
                }
            }
        }
    }

    auto GameInteractionSystem::bindKey(engine::enums::Key key, uint8_t action, bool triggerOnPress) -> void
    {
        this->_keybinds[key] = {action, triggerOnPress};
    }

    auto GameInteractionSystem::bindAction(unsigned int action, std::function<void()> callback) -> void
    {
        this->_callbacks[action] = std::move(callback);
    }
}
