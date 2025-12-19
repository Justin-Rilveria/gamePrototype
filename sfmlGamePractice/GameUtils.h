#pragma once

#include <random>

//sf::Font font("ARIAL.TTF");

inline float dmgVariance(std::mt19937& gen) {
	std::uniform_real_distribution<float> dist(0.8f, 1.2f);
	return dist(gen);
}

inline float critChance(std::mt19937& gen) {
	std::uniform_real_distribution<float> dist(0.f, 100.f); // for crit chance
	return dist(gen);;
}
