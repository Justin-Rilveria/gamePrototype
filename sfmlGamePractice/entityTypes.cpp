#include "entityTypes.h"

// Database of enemy types and their stats for easy enemy creation
// Access stats by calling bestiary.at(enemyType::skeleton) 
std::unordered_map<entityType, entityStats, enumClassHash> bestiary = {
	// key,					{ hp, atk, def, spd,	crit, scaleFactors	textureFilePath }
	
	{ entityType::skeleton,	{ 75,	8,	5,	200,	0.f,	{1.f, 1.f},		"Images/skull.png" } },
	{ entityType::orc,		{ 150,	25,	18,	350,	0.f,	{10.f, 10.f},		"Images/orc.png" } },
	{ entityType::goblin,	{ 80,	10,	3,	400,	0.f,	{0.1f, 0.1f},		"Images/sonic.png" } },
	{ entityType::dragon,	{ 300,	50,	20, 300, 0.f,	{3.f, 3.f},		"Images/skull.png" } },
	{ entityType::knight,	{ 200,	30, 20, 300, 0.f,	{5.f, 5.f},		"Images/sword.png" } },
	{ entityType::zombie,	{ 120,	20, 8, 150, 0.f,	{1.f, 1.f},		"Images/skull.png" } },
	{ entityType::troll,	{ 250,	35, 15, 100, 0.f,	{2.f, 2.f},		"Images/skull.png" } },
	{ entityType::player,	{ 100,	20,	8,	1250,	50.f, {10.f, 10.f},		"Images/soldier.png"}}
};
