/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** Collider
*/

#pragma once

namespace components
{
    class Collider
    {
        public:
            Collider(float width, float height);

            ~Collider() = default;

            Collider(const Collider &other) = default;

            Collider(Collider &&other) noexcept = default;

            auto operator=(const Collider &other) -> Collider &;

            auto operator=(Collider &&other) noexcept -> Collider &;

            auto operator==(const Collider &other) const noexcept -> bool;

            auto operator!=(const Collider &other) const noexcept -> bool;

            auto getWidth(void) const noexcept -> float;

            auto getHeight(void) const noexcept -> float;

            auto getTag(void) const noexcept -> int;

            auto isActive(void) const noexcept -> bool;

            auto setWidth(float width) -> void;

            auto setHeight(float height) -> void;

            auto setTag(int tag) -> void;

            auto setActive(bool active) -> void;

        private:
            float _width;
            float _height;
            int _tag;
            bool _active;
    };
}
