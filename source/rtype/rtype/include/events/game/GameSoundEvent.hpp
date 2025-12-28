/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** GameSoundEvent
*/

#pragma once
#include "enums/SoundType.hpp"
#include "events/Event.hpp"
#include "math/Point2D.hpp"
namespace rtype::events
{
    class GameSoundEvent : public Event
    {
        public:
            /**
             * @brief Construct a new Game Sound Event object
             *
             * @param soundId The ID of the sound to play
             * @param volume The volume of the sound (default is 1.0F)
             */
            GameSoundEvent(enums::EventOrigin origin, rtype::enums::SoundType soundType, float volume = 1.0F);

            /**
             * @brief Destroy the Game Sound Event object
             */
            ~GameSoundEvent() = default;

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
     * @brief Stream insertion operator for GameSoundEvent
     *
     * @param os The output stream
     * @param event The GameSoundEvent to insert
     * @return std::ostream& The output stream
     */
    auto operator<<(std::ostream &os, const GameSoundEvent &event) -> std::ostream &;
}
