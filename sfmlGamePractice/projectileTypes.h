#pragma once

#include <unordered_map>
#include <SFML/Graphics.hpp>
#include <string>
#include "EnumHash.h"

// projectile types
enum class projectileType : int {
	// Arrow types
	woodArrow, ironArrow, steelArrow,

	// Magic types
	fireBall, iceSpike, lightning,

	// Just a count of projectile types
	Count
};

struct projectileData {
	int attackPower;
	float critRate;
	float speed;
	sf::Vector2f scaleFactors;
	std::string textureFilePath;
};


// Database declaration (use the concrete specialization type as the unordered_map Hasher)
extern std::unordered_map<projectileType, projectileData, enumClassHash> projectileDatabase;