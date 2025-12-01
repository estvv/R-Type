/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Context
*/

#pragma once

#include <asio.hpp>

namespace engine::network
{
    /**
     * @brief Class managing the ASIO io_context
     */
    class Context
    {
        public:
            /**
             * @brief Construct a new Context object
             */
            Context(void) = default;

            /**
             * @brief Construct a new Context object
             */
            Context(const Context &) = delete;

            /**
             * @brief Assign a Context object
             */
            auto operator=(const Context &) -> Context & = delete;

            /**
             * @brief Destroy the Context object
             */
            ~Context() = default;

            /**
             * @brief Run the io_context event loop
             */
            auto run(void) -> void;

            /**
             * @brief Stop the io_context event loop
             */
            auto stop(void) -> void;

            /**
             * @brief Get the Instance object
             *
             * @return The instance of asio::io_context
             */
            auto getInstance(void) -> asio::io_context &;

        private:
            /**
             * @brief The ASIO io_context instance
             */
            asio::io_context _ioContext;
    };
}
