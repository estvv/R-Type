/*
** EPITECH PROJECT, 2025
** mirror
** File description:
** NetworkID
*/

#pragma once

#include <cstddef>

namespace game::components
{

    class NetworkID
    {
        public:
            NetworkID(int id);

            ~NetworkID() = default;

            auto getID(void) const -> int;

            auto setID(int id) -> void;

        private:
            int _id;
    };
}
