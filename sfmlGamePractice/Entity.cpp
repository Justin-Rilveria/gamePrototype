// beginning of entity.cpp

#include "Entity.h"
#include <iostream>
#include <SFML/Graphics.hpp>
#include <algorithm>
#include "textureManager.h"
#include "Weapon.h"

/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Entity Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
//------------------------------------ Cons/Dest ------------------------------------//
Entity::Entity(entityType type, float x, float y) : type(type), 
	stats(bestiary.at(type)),									// assign stats from bestiary
	currentPosition(x, y)
{
	sprite = std::make_unique<sf::Sprite>								// construct the sprite with the loaded texture
		(textureManager::get(stats.textureFilePath));

	sprite->setScale(stats.scaleFactors);								// adjust scale as needed

	sf::FloatRect bounds = sprite->getLocalBounds();					// set origin on texture to center
	sf::Vector2f origin(bounds.size.x / 2, bounds.size.y / 2);
	sprite->setOrigin(origin);

	sprite->setPosition(currentPosition);
}
Entity::~Entity() { std::cout << "Enemy Destroyed" << std::endl; };
int Entity::enemyDefeatedCount = 0;								// initialize static member

//------------------------------------ Getters ------------------------------------//
// stats
int Entity::getHealth() const { return stats.health; }
int Entity::getAttackPower() const { return stats.attack; }
int Entity::getDefensePower() const { return stats.defense; }
float Entity::getHitCooldown() const { return hitCooldown; }
float Entity::getHitTimer() const { return hitTimer; }
float Entity::setHitTimer(float time) { hitTimer = time; return hitTimer; }
float Entity::getCritRate() const { return stats.critRate; }

// position
float Entity::getCurrentPositionX() const { return currentPosition.x; }
float Entity::getCurrentPositionY() const { return currentPosition.y; }
sf::Vector2f Entity::getCurrentPosition() const { return currentPosition; }


//------------------------------------ Methods ------------------------------------//
void Entity::move(float dirX, float dirY, float deltaTime)
{	
	float magnitude = sqrt((dirX * dirX) + (dirY * dirY));
	if (magnitude != 0) { dirX /= magnitude; dirY /= magnitude; }
	float dx = dirX * stats.speed * deltaTime;
	float dy = dirY * stats.speed * deltaTime;
	currentPosition.x += dx;
	currentPosition.y += dy;
}
void Entity::knockback(float forceX, float forceY) {
	float currentX = getCurrentPositionX();
	float currentY = getCurrentPositionY();
	float playerPositionX = forceX;
	float playerPositionY = forceY;

	float knockbackX = currentX - playerPositionX;
	float knockbackY = currentY - playerPositionY;

	float magnitude = sqrt((knockbackX * knockbackX) + (knockbackY * knockbackY));
	sf::Vector2f knockbackVector(0.f, 0.f);
	if (magnitude != 0){ knockbackVector = sf::Vector2f(knockbackX, knockbackY) / magnitude; }

	currentPosition.x += knockbackForce * knockbackVector.x;
	currentPosition.y += knockbackForce * knockbackVector.y;
}
void Entity::takeDamage(int damage)
{
	int effectiveDamage = std::max(0, damage - stats.defense);
	stats.health -= effectiveDamage;
	if (stats.health <= 0) 
	{
		enemyDefeatedCount++;
		stats.health = 0;
		std::cout << "Entity was defeated!" << std::endl;
	}

}
void Entity::handleBlinkingEffect() {
	float blinkInterval = 0.05f;											// rate of blink
	int blinkPhase = static_cast<int>(hitTimer / blinkInterval);
	if (blinkPhase % 2 == 0) sprite->setColor(sf::Color(255, 255, 255, 0));	// flash red when hit
	else sprite->setColor(sf::Color(255, 255, 255, 255)); 					// normal color
	if (hitTimer <= 0.f)  sprite->setColor(sf::Color(255, 255, 255, 255));	// reset to normal color
}
void Entity::draw(sf::RenderWindow& window){ window.draw(*sprite); }
void Entity::update(float deltaTime)
{
	move(0.f, 0.f, deltaTime); // default no movement
	sprite->setPosition(currentPosition);
}
void Entity::handleHitBy(Entity& entity, std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen) {
	if (getHitTimer() > 0.f) return; // if was recently hit, do not execute below code

	knockback(entity.getCurrentPositionX(), entity.getCurrentPositionY());

	float rawDamage = entity.getAttackPower() * dmgVariance(gen);
	bool isCrit = entity.getCritRate() > +critChance(gen);
	if (isCrit) rawDamage *= 2.f;

	takeDamage(rawDamage);

	int damageDealt = std::max(0.f, rawDamage - getDefensePower());
	dmgList.push_back(std::make_unique<damageNumbers>(
		damageDealt, isCrit, getCurrentPositionX(), getCurrentPositionY(), font));

	setHitTimer(getHitCooldown());

};




/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Player Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////

//------------------------------------ Cons/Dest ------------------------------------//
Player::Player(entityType type, float x, float y) : Entity(type, x, y)	// when trying to modify base class constructor, call it here. the initializer list must																		
{																		// call the base class constructor if its a child class.		
	hitCooldown = 2.5f;													// override default hit cooldown for player
	knockbackForce = 500.f;	
}

//------------------------------------ Getters/Setters ------------------------------------//
// stats     

void Player::setDefensePower(int def) { stats.defense += def; }
void Player::setAttackPower(int atk) { stats.attack += atk; }
//sf::Vector2f Player::getPosition() const {return currentPosition;}

//------------------------------------ Methods ------------------------------------//
void Player::takeDamage(int damage)
{	
	int effectiveDamage = std::max(0, damage - stats.defense);
	stats.health -= effectiveDamage;

	// Incomplete GameOver
	if (stats.health <= 0)
	{
		stats.health = 0;
		// std::cout << "Player was defeated!" << std::endl;
		// add code for player defeat (e.g., game over screen) here
		// add code for player defeat (e.g., game over screen) here
	}
}
void Player::attack(sf::Vector2f mousePos, sf::Vector2f playerPosition) {
	if (equippedWeapon)
		equippedWeapon->attack(mousePos, playerPosition);
}
void Player::draw(sf::RenderWindow& window)
{
	window.draw(*sprite);
	if (equippedWeapon) equippedWeapon->draw(window);
}
PlayerInputs Player::handleInputs(sf::RenderWindow& window)
{
	PlayerInputs inputs;
	
	// Get keyboard input
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)) inputs.dirY = -1.f;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A)) inputs.dirX = -1.f;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)) inputs.dirY = 1.f;
	if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D)) inputs.dirX = 1.f;

	// Get mouse button and position input
	if (sf::Mouse::isButtonPressed(sf::Mouse::Button::Left)) {
		inputs.mousePos = sf::Mouse::getPosition(window);
		inputs.worldPos = window.mapPixelToCoords(inputs.mousePos);
		inputs.isAttacking = true;
	}
	else { inputs.isAttacking = false; }

	// Return inputs struct for use in update()
	return inputs;
}
void Player::equip(std::unique_ptr<Weapon> newWeapon) { equippedWeapon = std::move(newWeapon); }
void Player::update(float deltaTime, sf::RenderWindow& window)
{
	PlayerInputs inputs = handleInputs(window);
	
	// compute mouse world position (used for aiming and for onOwnerUpdate)
	inputs.mousePixel = sf::Mouse::getPosition(window);
	inputs.mouseWorld = window.mapPixelToCoords(inputs.mousePixel);

	// pass mouse and player position
	if (equippedWeapon) equippedWeapon->update(deltaTime, inputs.mouseWorld, currentPosition);
	if (inputs.isAttacking) attack(inputs.worldPos, currentPosition);
	move(inputs.dirX, inputs.dirY, deltaTime);
	
	hitTimer -= deltaTime;
	hitTimer = std::clamp(hitTimer, 0.f, hitCooldown);
	handleBlinkingEffect();

	sprite->setPosition(currentPosition);
}

// forward weapon collision checks to equipped weapon
void Player::handleWeaponCollisions(Entity& enemy, std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen) {
	if (equippedWeapon) equippedWeapon->handleCollisions(enemy, *this,  dmgList, font, gen);
}




/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Enemy Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
void Enemy::update(float deltaTime,  Entity& player)
{
	vectorToPlayer = simpleChase(player);
	
	move(vectorToPlayer.x, vectorToPlayer.y, deltaTime); 
	
	hitTimer -= deltaTime;
	hitTimer = std::clamp(hitTimer, 0.f, hitCooldown);
	handleBlinkingEffect();
	
	sprite->setPosition(currentPosition);
}
sf::Vector2f Enemy::simpleChase(Entity& player) {

	float enemyX = Enemy::getCurrentPositionX();
	float enemyY = Enemy::getCurrentPositionY();

	float playerX = player.getCurrentPositionX();
	float playerY = player.getCurrentPositionY();

	float dx = playerX - enemyX;
	float dy = playerY - enemyY;

	float magnitude = sqrt((dx) * (dx)+(dy) * (dy));
	sf::Vector2f vectorToPlayer(0.f, 0.f);
	if (magnitude != 0) vectorToPlayer = sf::Vector2f(dx, dy) / magnitude;
	return vectorToPlayer;
}



