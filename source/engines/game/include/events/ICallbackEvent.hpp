/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ICallbackEvent
*/

#pragma once

namespace rtype::events
{
    class ICallbackEvent
    {
        public:
            /**
             * @brief Destroy the ICallbackEvent object
             */
            virtual ~ICallbackEvent() = default;
    };
}
