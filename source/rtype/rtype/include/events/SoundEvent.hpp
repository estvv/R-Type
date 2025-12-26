/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** SoundEvent
*/

#pragma once
#include "events/Event.hpp"
#include "math/Point2D.hpp"
#include "enums/SoundType.hpp"

namespace rtype::events
{
    class SoundEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Sound Event object
             *
             * @param soundId The ID of the sound to play
             * @param volume The volume of the sound (default is 1.0f)
             */
            SoundEvent(EventOrigin origin, rtype::enums::SoundType soundType, float volume = 1.0f);

            /**
             * @brief Destroy the Sound Event object
             */
            ~SoundEvent() = default;

            /**
             * @brief Get the Sound ID object
             *
             * @return std::string The sound ID
             */
            auto getSoundType(void) const -> rtype::enums::SoundType;

            /**
             * @brief Get the Sound Key object
             *
             * @return std::string The sound key
             */
            auto getSoundKey(void) const -> std::string;

            /**
             * @brief Get the Volume object
             *
             * @return float The volume
             */
            auto getVolume(void) const -> float;

        private:
            rtype::enums::SoundType _soundType;
            float _volume;
    };

    /**
     * @brief Stream insertion operator for SoundEvent
     *
     * @param os The output stream
     * @param event The SoundEvent to insert
     * @return std::ostream& The output stream
     */
    std::ostream &operator<<(std::ostream &os, const SoundEvent &event);
}
