/*
** EPITECH PROJECT, 2025
** RTYPE_second
** File description:
** SoundEvent
*/

#include "events/SoundEvent.hpp"

namespace rtype::events
{
    auto operator<<(std::ostream &os, const SoundEvent &event) -> std::ostream &
    {
        return os << "SoundEvent {" << " soundType: " << static_cast<int>(event.getSoundType()) << ", volume: " << event.getVolume() << " }";
    }

    SoundEvent::SoundEvent(EventOrigin origin, rtype::enums::SoundType soundType, float volume) :
        Event(origin), _soundType{soundType}, _volume{volume}
    {
    }

    auto SoundEvent::getSoundType(void) const -> rtype::enums::SoundType
    {
        return this->_soundType;
    }

    auto SoundEvent::getSoundKey(void) const -> std::string
    {
        switch (this->_soundType) {
            case rtype::enums::SoundType::SHOOT:
                return "shoot";
            case rtype::enums::SoundType::EXPLOSION:
                return "explosion";
            case rtype::enums::SoundType::GAME_START:
                return "game_start";
            case rtype::enums::SoundType::BUTTON_CLICK:
                return "button_click";
            default:
                return "none";
        }
    }

    auto SoundEvent::getVolume(void) const -> float
    {
        return this->_volume;
    }
}
