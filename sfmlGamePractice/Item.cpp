//source file for item

#include "Item.h"
#include <iostream>

/////////////////////////////////// Item Class ///////////////////////////////////
Item::Item(int atk, int def, float x, float y, const std::string& textureFile) 
	: attackPower(atk), 
	defensePower(def), 
	currentPosition(x,y), 
	textureFilePath(textureFile)
{
	if (!texture.loadFromFile(textureFile)) {
		std::cerr << "Failed to load texture: " << textureFile << std::endl;
	}
	// construct the sprite with the loaded texture
	sprite = std::make_unique<sf::Sprite>(texture);
	sprite->setPosition(currentPosition);
	sf::Vector2f scaleFactors(2.f, 2.f);
	
	sprite->setScale(scaleFactors); // Scale down the sprite if needed
}
Item::~Item() { std::cout << textureFilePath << " was destroyed" << std::endl; };

int Item::getAttackPower() const { return attackPower; }
int Item::getDefensePower() const { return defensePower; }
bool Item::getIsCollected() const { return isCollected; }
void Item::update(float deltaTime) 
{
	if (isCollected)
	{
		sf::Vector2f offScreen(-1000.f, -1000.f);
		sprite->setPosition(offScreen); // move off-screen
	}
	else
	{
		sprite->setPosition(currentPosition);
	}

}
void Item::isCollect() { isCollected = true; }
void Item::draw(sf::RenderWindow& window)
{
	
	window.draw(*sprite);

}
sf::FloatRect Item::getGlobalBounds() const {
	return sprite ? sprite->getGlobalBounds() : sf::FloatRect();
}