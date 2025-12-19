#pragma once

#include <unordered_map>
#include <SFML/Graphics.hpp>
#include "EnumHash.h"

// Define enemy types for keys in the unordered_map; expand as needed
enum class entityType {
	skeleton, orc, goblin, dragon, knight, zombie, troll,
	player,
	count // to keep track of the number of enemy types
};

// Define enemy stats for values in the unordered_map; expand as needed
struct entityStats {
	int health, attack, defense, speed;
	float critRate;
	sf::Vector2f scaleFactors;
	std::string textureFilePath;
};



// Database of enemy types and their stats for easy enemy creation; access by calling bestiary.at(enemyType::skeleton) etc.
extern std::unordered_map<entityType, entityStats, enumClassHash> bestiary;