/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** Drawable
*/

#pragma once

#include <memory>
#include "graphic/library/textures/ITexture.hpp"

namespace graphic::components
{
    class Drawable
    {
        public:
            /**
             * @brief Construct a new Drawable object
             *
             * @param texture The texture of the drawable
             * @param width The width of the drawable
             * @param height The height of the drawable
             */
            Drawable(std::shared_ptr<graphic::library::textures::ITexture> texture, float width, float height);

            /**
             * @brief Construct a new Drawable object
             *
             * @param other The other Drawable to copy from
             */
            ~Drawable() = default;

            /**
             * @brief Copy constructor
             *
             * @param other The other Drawable to copy from
             */
            Drawable(const Drawable &other) = default;

            /**
             * @brief Move constructor
             *
             * @param other The other Drawable to move from
             */
            Drawable(Drawable &&other) noexcept;

            /**
             * @brief Copy assignment operator
             *
             * @param other The other Drawable to copy from
             * @return Drawable& Reference to this Drawable
             */
            auto operator=(const Drawable &other) -> Drawable &;

            /**
             * @brief Move assignment operator
             *
             * @param other The other Drawable to move from
             * @return Drawable& Reference to this Drawable
             */
            auto operator=(Drawable &&other) noexcept -> Drawable &;

            /**
             * @brief Equality operator
             *
             * @param other The other Drawable to compare with
             * @return true If the Drawables are equal
             * @return false If the Drawables are not equal
             */
            auto operator==(const Drawable &other) const noexcept -> bool;

            /**
             * @brief Inequality operator
             *
             * @param other The other Drawable to compare with
             * @return true If the Drawables are not equal
             * @return false If the Drawables are equal
             */
            auto operator!=(const Drawable &other) const noexcept -> bool;

            /**
             * @brief Get the Width object
             *
             * @return float The width of the drawable
             */
            [[nodiscard]] auto getWidth(void) const -> float;

            /**
             * @brief Get the Height object
             *
             * @return float The height of the drawable
             */
            [[nodiscard]] auto getHeight(void) const -> float;

            /**
             * @brief Get the Texture object
             *
             * @return std::shared_ptr<graphic::library::textures::ITexture> The texture of the drawable
             */
            [[nodiscard]] auto getTexture(void) const -> std::shared_ptr<graphic::library::textures::ITexture>;

            /**
             * @brief Set the Width object
             *
             * @param width The new width of the drawable
             */
            auto setWidth(float width) -> void;

            /**
             * @brief Set the Height object
             *
             * @param height The new height of the drawable
             */
            auto setHeight(float height) -> void;

            /**
             * @brief Set the Texture object
             *
             * @param texture The new texture of the drawable
             */
            auto setTexture(std::shared_ptr<graphic::library::textures::ITexture> texture) -> void = delete;

        private:
            /**
             * @brief The width of the drawable
             */
            float _width;

            /**
             * @brief The height of the drawable
             */
            float _height;

            /**
             * @brief The texture of the drawable
             */
            std::shared_ptr<graphic::library::textures::ITexture> _texture;
    };
}
