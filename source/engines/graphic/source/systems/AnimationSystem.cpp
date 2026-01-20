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
        auto &background = r.getComponents<graphic::components::Background>();
        float dt = this->_graphics->getFrameTime();

        for (auto &&[i, animation, rect, stateComp] : engine::ecs::Zipper(animations, rectangles, states)) {
            if (r.entityHasComponent<graphic::components::Background>(background, i)) {
                continue;
            }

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

                        if (state == rtype::enums::STATE_TYPE::ATTACKING) {
                            animation.playAnimation(rtype::enums::STATE_TYPE::ATTACKING);
                            stateComp.setNewState(rtype::enums::STATE_TYPE::DEFAULT);
                        } else {
                            if (animation.getKey() == "EXPLOSION") {
                                r.killEntity(engine::ecs::Entity(i)); //! ça casse peut-être windows
                                continue;
                            }
                            animation.setCurrentFrame(animation.getNbFrame() - 1);
                        }
                    }
                }
                animation.setElapsedTime(0.0F);
            }
            auto animData = animation.getAnimation(animation.getCurrentState());
            float startX = 0.0F;
            float startY = 0.0F;

            if (animData.size() >= 2) {
                startX = animData[0];
                startY = animData[1];
            }

            float newX = static_cast<float>(startX + animation.getOffsetX() + (animation.getCurrentFrame() * animation.getWidth()));
            float newY = static_cast<float>(startY + animation.getOffsetY());

            animation.setCurrentX(newX);
            animation.setCurrentY(newY);
        }
    }
}
