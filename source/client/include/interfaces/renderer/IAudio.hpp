/*
** EPITECH PROJECT, 2025
** r-type
** File description:
** IAudio
*/

#pragma once

namespace renderer
{
    class IAudio
    {
        public:
            /**
             * @brief Destroy the IAudio object
             */
            ~IAudio() = default;

            /**
             * @brief Init the audio device
             */
            virtual void initAudioDevice(void) = 0;

            /**
             * @brief Close the audio device
             */
            virtual void closeAudioDevice(void) = 0;
    };
};
