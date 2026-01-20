/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** SoundEvent
*/

#include "events/game/GameSoundEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const GameSoundEvent &event) -> std::ostream &
    {
        return os << "GameSoundEvent {" << " soundType: " << static_cast<int>(event.getSoundType()) << ", volume: " << event.getVolume() << " }";
    }

    GameSoundEvent::GameSoundEvent(enums::EventOrigin origin, rtype::enums::SoundType soundType, float volume) :
        Event(origin), _soundType{soundType}, _volume{volume}
    {
    }

    auto GameSoundEvent::getSoundType(void) const -> rtype::enums::SoundType
    {
        return this->_soundType;
    }

    auto GameSoundEvent::getSoundKey(void) const -> std::string
    {
        switch (this->_soundType) {
            case rtype::enums::SoundType::SHOOT:
                return "shoot";
            case rtype::enums::SoundType::EXPLOSION:
                return "explosion";
            case rtype::enums::SoundType::POWER_UP:
                return "power_up";
            case rtype::enums::SoundType::LOSE:
                return "lose";
            case rtype::enums::SoundType::WIN:
                return "win";
            case rtype::enums::SoundType::BOSS:
                return "boss";
            default:
                return "none";
        }
    }

    auto GameSoundEvent::getVolume(void) const -> float
    {
        return this->_volume;
    }
}
