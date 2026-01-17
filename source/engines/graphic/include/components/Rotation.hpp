/*
** EPITECH PROJECT, 2026
** RTYPE_third
** File description:
** Rotation
*/

#pragma once

namespace graphic::components
{
    class Rotation
    {
        public:
            /**
             * @brief Construct a new Rotation object
             *
             * @param angle
             */
            Rotation(float angle);

            /**
             * @brief Copy constructor
             *
             * @param rotation The rotation to copy
             */
            Rotation(const Rotation &rotation) = default;

            /**
             * @brief Move constructor
             *
             * @param rotation The rotation to move
             */
            Rotation(Rotation &&rotation) noexcept;

            /**
             * @brief Destroy the Rotation object
             */
            ~Rotation() = default;

            /**
             * @brief Copy assignment operator
             *
             * @param rotation The rotation to copy
             * @return A reference to this rotation
             */
            auto operator=(const Rotation &rotation) -> Rotation &;

            /**
             * @brief Move assignment operator
             *
             * @param rotation The rotation to move
             * @return A reference to this rotation
             */
            auto operator=(Rotation &&rotation) noexcept -> Rotation &;

            /**
             * @brief Get the rotation angle
             *
             * @return The rotation angle
             */
            auto getAngle(void) const -> float;

            /**
             * @brief Set the rotation angle
             *
             * @param angle The new rotation angle
             */
            auto setAngle(float angle) -> void;

        private:
            /**
             * @brief The rotation angle
             */
            float _angle = 0.0F;
    };
}
