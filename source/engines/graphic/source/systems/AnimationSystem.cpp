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

    auto AnimationSystem::operator()(Registry &r, SparseArray<Animation> &animations, SparseArray<Drawable> &drawables, SparseArray<Rectangle> &rectangles) -> void
    {
        float dt = this->_graphics->getFrameTime();

        for (auto &&[i, animation] : engine::ecs::Zipper(animations)) {
            animation.setElapsedTime(animation.getElapsedTime() + dt);

            if (animation.getElapsedTime() >= (1.0F / animation.getSpeed())) {
                animation.setCurrentFrame(animation.getCurrentFrame() + 1);
                if (animation.getCurrentFrame() >= animation.getNbFrame()) {
                    if (animation.isLooping()) {
                        animation.setCurrentFrame(0);
                    } else {
                        r.killEntity(r.getEntity(i));
                        continue;
                    }
                }
                float newX = (float)(animation.getOffsetX() + (animation.getCurrentFrame() * animation.getWidth()));
                float newY = (float)animation.getOffsetY();

                animation.setCurrentX(newX);
                animation.setCurrentY(newY);

                animation.setElapsedTime(0.0F);
            }

            if (i < drawables.size() && drawables[i]) {
                drawables[i]->setX(animation.getCurrentX());
                drawables[i]->setY(animation.getCurrentY());
            }

            if (i < rectangles.size() && rectangles[i]) {
                rectangles[i]->setWidth((float)animation.getWidth());
                rectangles[i]->setHeight((float)animation.getHeight());
            }
        }
    }
}
