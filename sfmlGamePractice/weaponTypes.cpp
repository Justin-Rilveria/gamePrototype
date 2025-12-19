#include "weaponTypes.h"
#include <SFML/System.hpp>
#include <string>

std::unordered_map<weaponType, weaponData, enumClassHash> weaponDatabase = {
	// Key,					{ attackPower, critRate, useRate,				scaleFactors,	textureFilePath }
	// Sword types
	{ weaponType::Sword,		{ 10,	30.f,	0.4f,	{10.f, 10.f},		"Images/sword.png" } },
	{ weaponType::ironSword,	{ 25,	15.f,	0.8f,	{5.f, 5.f},		"Images/iron_sword.png" } },
	{ weaponType::steelSword,	{ 40,	20.f,	0.6f,	{5.f, 5.f},		"Images/steel_sword.png" } },
	// Bow types
	{ weaponType::Bow,			{ 5,	5.f,	1.0f,	{5.f, 5.f},		"Images/px_bow.png" } },
	{ weaponType::longBow,		{ 20,	10.f,	1.2f,	{5.f, 5.f},		"Images/long_bow.png" } },
	{ weaponType::crossBow,		{ 35,	15.f,	0.9f,	{5.f, 5.f},		"Images/cross_bow.png" } }
};
