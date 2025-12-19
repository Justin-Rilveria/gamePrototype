#pragma once

#include <unordered_map>
#include <SFML/Graphics.hpp>
#include <string>
#include "EnumHash.h"

// Weapon types
enum class weaponType : int {
	// Sword types
	Sword, ironSword, steelSword,

	// Bow types
	Bow, longBow, crossBow,

	// Just a count of weapon types
	Count
};

struct weaponData {
	int attackPower;
	float critRate;
	float useRate; // how fast the weapon can be used (attacks per second)
	sf::Vector2f scaleFactors;
	std::string textureFilePath;
};


// Database declaration (use the concrete specialization type as the unordered_map Hasher)
extern std::unordered_map<weaponType, weaponData, enumClassHash> weaponDatabase;