/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** Type
*/

#pragma once

namespace rtype::components
{
    class Type
    {
        public:
            Type(int id);

            Type(const Type &other) = default;

            Type(Type &&other) noexcept = default;

            ~Type() = default;

            auto operator=(const Type &other) -> Type &;
            auto operator=(Type &&other) noexcept -> Type &;

            auto getType(void) const -> int;

            auto setType(int id) -> void;

        private:
            int _id;
    };
}
