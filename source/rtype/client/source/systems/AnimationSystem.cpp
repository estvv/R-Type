/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** AnimationSystem
*/

#include "systems/AnimationSystem.hpp"

namespace rtype::systems
{
    auto AnimationSystem::operator()([[maybe_unused]] engine::ecs::Registry &r, engine::ecs::SparseArray<rtype::components::Animation> &animations,
                                     engine::ecs::SparseArray<graphic::components::Drawable> &drawables) -> void
    {
        float dt = GetFrameTime();

        for (auto &&[i, animation] : engine::ecs::Zipper(animations)) {
            animation.setElapsedTime(animation.getElapsedTime() + dt);

            if (animation.getElapsedTime() >= (1.0F / animation.getSpeed())) {
                animation.setCurrentFrame(animation.getCurrentFrame() + 1);
                if (animation.getCurrentFrame() >= animation.getNbFrame()) {
                    if (animation.isLooping()) {
                        animation.setCurrentFrame(0);
                    } else {
                        animation.setCurrentFrame(animation.getNbFrame() - 1);
                    }
                }
                animation.setCurrentX((float)(animation.getCurrentFrame() * animation.getWidth()));
                animation.setElapsedTime(0.0F);
            }

            if (i < drawables.size() && drawables[i]) {
                drawables[i]->setX(animation.getCurrentX());
            }
        }
    }
}
