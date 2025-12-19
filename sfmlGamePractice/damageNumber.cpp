#include "damageNumber.h"
#include <iostream>
#include <random>
#include <algorithm>
#include "Config.h"
/////////////////////////////////// Damage Number Function ///////////////////////////////////

// the stuff that comes after the colon is the initializer list, same as just initializing variables
//in a constructor body

damageNumbers::damageNumbers(int dmg, bool isCrit, float x, float y, const sf::Font& font) 
	: damage(dmg)
	, positionX(x)
	, positionY(y)
	, text(font, std::to_string(dmg)
	, std::clamp(50 + (1*dmg) , 0, 100))
{
	text.setFillColor(isCrit ? sf::Color::Yellow : sf::Color::White);
	text.setOutlineColor(sf::Color::Black);
	text.setOutlineThickness(5.f);

};

damageNumbers::~damageNumbers() { /*std::cout << "Damage number destroyed" << std::endl;*/ };

// Constructor
void damageNumbers::spawnDamageNumber(int damage, float x, float y, float deltaTime)
{
sf::Vector2f position(positionX, positionY);
	text.setPosition(position);
	lifetimeTimer += deltaTime;

}

// Getters
float damageNumbers::getLifetimeTimer() const { return lifetimeTimer; }
float damageNumbers::getLifetime() const { return lifetime; }
float damageNumbers::getPositionX() const { return positionX; }
float damageNumbers::getPositionY() const { return positionY; }
float damageNumbers::getDamage() const { return damage; }

void damageNumbers::draw(sf::RenderWindow& window) { window.draw(text); }
sf::Text& damageNumbers::setTextColor(sf::Color color){
	text.setFillColor(color);
	return text;
}


std::random_device rd;
std::mt19937 gen(rd());
std::uniform_real_distribution<float> roll(0.f, 1.f);

float critChance = roll(gen);



// what i want: when the player character attacks the enemy, construct a damage number at the enemy's position
// the damage number will float upwards and fade out over time
// this requires



/*
* 
// this method takes as input a vector of unique pointers to damageNumbers objects and adds new damageNumbers to it according to the
// parameters passed in. In other words, this basically constructs a new damage number and adds it to the list of active damage numbers...
// its the same things as constructing a new damage number and pushing it to the vector, but wrapped in a function for cleanliness
void addDamageNumber(int damage, float x, float y, const sf::Font& font, std::vector<std::unique_ptr<damageNumbers>>& dmgNumbersList) {
	dmgNumbersList.push_back(std::make_unique<damageNumbers>(damage, x, y, font));
}

if (Config::damageNumbersOn) {
	addDamageNumber(damageDealt, enemy->getCurrentPositionX(), enemy->getCurrentPositionY(), font, dmgNumbersList);
};
*/
