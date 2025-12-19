#include "projectileTypes.h"

std::unordered_map<projectileType, projectileData, enumClassHash> projectileDatabase = {
	// type						atk	crit spd	scale	textureFilePath
	{projectileType::woodArrow, {2, 5.f, 5000.f, {3.f, 3.f}, "Images/arrow.png"}},
	{projectileType::ironArrow, {10, 5.f, 1000.f, {1.f, 1.f}, "Images/arrow.png"}},
	{projectileType::steelArrow, {10, 5.f, 1000.f, {1.f, 1.f}, "Images/arrow.png"}},
	{projectileType::fireBall, {10, 5.f, 1000.f, {1.f, 1.f}, "Images/arrow.png"}},
	{projectileType::iceSpike, {10, 5.f, 1000.f, {1.f, 1.f}, "Images/arrow.png"}},
	{projectileType::lightning, {10, 5.f, 1000.f, {1.f, 1.f}, "Images/arrow.png"}},

};