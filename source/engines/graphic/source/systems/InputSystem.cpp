/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** InputSystem
*/

#include "systems/InputSystem.hpp"
#include "logger/Logger.hpp"

namespace graphic::systems
{
    InputSystem::InputSystem(std::shared_ptr<graphic::library::IInput> input) :
        _input(std::move(input))
    {
    }

    void InputSystem::operator()(Registry &, SparseArray<Controllable> &ctrls, SparseArray<Velocity> &vels)
    {
        for (auto &&[i, ctrl, vel] : engine::ecs::Zipper(ctrls, vels)) {
            vel.setVx(0.0F);
            vel.setVy(0.0F);

            bool up    = false;
            bool down  = false;
            bool left  = false;
            bool right = false;

            for (const auto &[key, action] : ctrl.getKeyMap()) {
                if (this->_input->isKeyDown(key)) {
                    switch (action) {
                        case rtype::enums::GameAction::MOVE_UP:
                            up = true;
                            break;
                        case rtype::enums::GameAction::MOVE_DOWN:
                            down = true;
                            break;
                        case rtype::enums::GameAction::MOVE_LEFT:
                            left = true;
                            break;
                        case rtype::enums::GameAction::MOVE_RIGHT:
                            right = true;
                            break;
                        default:
                            break;
                    }
                }
            }

            if (up) {
                vel.setVy(vel.getVy() - 1.0F);
            }
            if (down) {
                vel.setVy(vel.getVy() + 1.0F);
            }
            if (left) {
                vel.setVx(vel.getVx() - 1.0F);
            }
            if (right) {
                vel.setVx(vel.getVx() + 1.0F);
            }

            // Calcul de la vitesse finale en fonction de la diagonale
            if (vel.getVx() != 0.0F && vel.getVy() != 0.0F) {
                float diagFactor = 1.0F / std::sqrt(2.0F);

                vel.setVx(vel.getVx() * diagFactor);
                vel.setVy(vel.getVy() * diagFactor);
            }

            // Appliquer la vitesse du Controllable
            vel.setVx(vel.getVx() * ctrl.getSpeed());
            vel.setVy(vel.getVy() * ctrl.getSpeed());
        }
    }
}
