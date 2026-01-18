/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** AnimationSystem
*/

#include "systems/AnimationSystem.hpp"

namespace graphic::systems
{
    AnimationSystem::AnimationSystem(const std::shared_ptr<graphic::library::IRender> &graphics) :
        _graphics(graphics)
    {
    }

    auto AnimationSystem::operator()(Registry &r, SparseArray<Animation> &animations, SparseArray<Rectangle> &rectangles, SparseArray<State> &states) -> void
    {
        float dt = this->_graphics->getFrameTime();

        for (auto &&[i, animation, rect, stateComp] : engine::ecs::Zipper(animations, rectangles, states)) {
            if (stateComp.getCurrentState() != animation.getCurrentState()) {
                animation.playAnimation(stateComp.getCurrentState());
            }

            animation.setElapsedTime(animation.getElapsedTime() + dt);

            if (animation.getElapsedTime() >= animation.getSpeed()) {
                animation.setCurrentFrame(animation.getCurrentFrame() + 1);
                if (animation.getCurrentFrame() >= animation.getNbFrame()) {
                    if (animation.isLooping()) {
                        animation.setCurrentFrame(0);
                    } else {
                        auto state = animation.getCurrentState();

                        if (state == rtype::enums::STATE_TYPE::DYING) {
                            r.killEntity(engine::ecs::Entity(i));
                            continue;
                        }
                        if (state == rtype::enums::STATE_TYPE::ATTACKING) {
                            animation.playAnimation(rtype::enums::STATE_TYPE::ATTACKING);
                            stateComp.setNewState(rtype::enums::STATE_TYPE::DEFAULT);
                        } else {
                            animation.setCurrentFrame(animation.getNbFrame() - 1);
                        }
                    }
                }
                float newX = (float)(animation.getOffsetX() + (animation.getCurrentFrame() * animation.getWidth()));
                float newY = (float)animation.getOffsetY();

                animation.setCurrentX(newX);
                animation.setCurrentY(newY);

                animation.setElapsedTime(0.0F);
            }

            if (i < rectangles.size() && rectangles[i]) {
                rectangles[i]->setWidth((float)animation.getWidth());
                rectangles[i]->setHeight((float)animation.getHeight());
            }
        }
    }
}
