/*
** EPITECH PROJECT, 2026
** R-Type
** File description:
** LobbySystem
*/

#pragma once

namespace client::systems
{
    class LobbySystem
    {
        public:
            /**
             * @brief Construct a new Lobby System object
             */
            LobbySystem() = default;

            /**
             * @brief Destroy the Lobby System object
             */
            ~LobbySystem() = default;

            /**
             * @brief Process controllable entities in the lobby
             *
             * @param r The ECS registry
             * @param ctrls Sparse array of Controllable components
             * @param netIds Sparse array of NetworkID components
             */
            // auto operator()(engine::ecs::Registry &r, engine::ecs::SparseArray<rtype::components::Controllable> &ctrls, engine::ecs::SparseArray<game::components::NetworkID> &netIds) -> void;

        private:
    };
}
