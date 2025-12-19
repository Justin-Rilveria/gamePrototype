#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Text.hpp>

/////////////////////////////////// Damage Numbers Class ///////////////////////////////////
// Base class branching Null and Active damage numbers
class damageNumber {
protected:

public:
	damageNumber() = default;
	~damageNumber() = default;
};

// Null Object Pattern for damageNumber
class NullDamageNumber : public damageNumber {
	public:
	NullDamageNumber() = default;
	~NullDamageNumber() = default;
};

class damageNumbers : damageNumber {
private:
	int damage;
	float positionX;
	float positionY;
	//const sf::Font font;
	sf::Text text;
	float lifetime = 0.5f;
	float lifetimeTimer = 0.f;

public:
	damageNumbers(int dmg, bool isCrit, float x, float y, const sf::Font& font);
	~damageNumbers();

	void spawnDamageNumber(int damage, float x, float y, float deltaTime);
	float getLifetimeTimer() const;
	float getLifetime() const;
	float getPositionX() const;
	float getPositionY() const;
	float getDamage() const;
	//void setLifetimeTimer(float time);
	void draw(sf::RenderWindow& window);
	sf::Text& setTextColor(sf::Color color);

};