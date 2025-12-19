//header file for item

#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>

class Item
{
protected:

	sf::Texture texture;
	
	std::unique_ptr<sf::Sprite> sprite; // change from sf::Sprite to pointer
	int attackPower, defensePower;
	sf::Vector2f currentPosition;
	bool isCollected = false;

public:
	std::string textureFilePath;
	Item(int atk, int def, float x, float y, const std::string& textureFile);
	~Item();

	int getAttackPower() const;
	int getDefensePower() const;
	bool getIsCollected() const;

	virtual void update(float deltaTime);
	void draw(sf::RenderWindow& window);
	void isCollect();

	// Add this getter to allow access to the sprite's global bounds
	sf::FloatRect getGlobalBounds() const;

};