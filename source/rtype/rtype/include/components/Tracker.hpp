/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** Tracker
*/

#pragma once

namespace rtype::components
{
    /**
     * @brief Component that makes an entity track another entity
     */
    class Tracker
    {
        public:
            /**
             * @brief Construct a new Tracker object
             *
             * @param followRate
             * @param maxDistance
             * @param speed
             */
            Tracker(float followRate, float maxDistance, float speed);

            /**
             * @brief Destroy the Tracker object
             */
            ~Tracker() = default;

            /**
             * @brief Get the Follow Rate object
             *
             * @return float
             */
            auto getFollowRate(void) const -> float;

            /**
             * @brief Get the Max Distance object
             *
             * @return float
             */
            auto getMaxDistance(void) const -> float;

            /**
             * @brief Get the Speed object
             *
             * @return float
             */
            auto getSpeed(void) const -> float;

        private:
            /**
             * @brief Follow rate of the tracker
             */
            float _followRate;

            /**
             * @brief Max distance of the tracker
             */
            float _maxDistance;

            /**
             * @brief Speed of the tracker
             */
            float _speed;
    };
}
