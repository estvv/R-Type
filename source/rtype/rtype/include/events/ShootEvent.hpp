
/*
** EPITECH PROJECT, 2025
** R-Type
** File description:
** ShootEvent
*/

#pragma once

#include "math/Point2D.hpp"

namespace rtype::events
{
	class ShootEvent
	{
		public:
			/**
			 * @brief Construct a new Shoot Event object
			 *
			 * @param networkID The network ID of the player
			 * @param missileID The ID of the missile entity
			 * @param x The x position
			 * @param y The y position
			 */
			ShootEvent(int networkID, int missileID, float x, float y) : _networkID(networkID), _missileID(missileID), _position(x, y) {}

			/**
			 * @brief Destroy the Shoot Event object
			 */
			~ShootEvent() = default;

			auto getNetworkID(void) const -> int { return this->_networkID; }

			auto getMissileID(void) const -> int { return this->_missileID; }

			auto getPosition(void) const -> engine::math::Point2D { return this->_position; }

			auto setPosition(const engine::math::Point2D &position) -> void { this->_position = position; }

			auto setMissileID(int id) -> void { this->_missileID = id; }

			auto setNetworkID(int networkID) -> void { this->_networkID = networkID; }

		private:
			int _networkID;
			int _missileID;
			engine::math::Point2D _position;
	};
}
