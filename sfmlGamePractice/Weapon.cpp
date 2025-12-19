// beginning of Weapon.cpp

#include "SFML/Graphics.hpp"
#include <iostream>
#include <cmath>
#include <algorithm>
#include <memory>
#include "textureManager.h"
#include "Weapon.h"
#include "Entity.h"

/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Projectiles Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
Projectile::Projectile(projectileType wtype_, const sf::Vector2f& startPos, sf::Vector2f dir) : ptype_(wtype_), pdata_(projectileDatabase.at(wtype_)), currentPosition(startPos), direction(dir) {
	// Normalize direction
	float len = std::sqrt(dir.x * dir.x + dir.y * dir.y);
	if (len != 0.f) direction /= len;

	sprite = std::make_unique<sf::Sprite>(textureManager::get(pdata_.textureFilePath));
	sprite->setScale(pdata_.scaleFactors);
	sf::FloatRect bounds = sprite->getLocalBounds();
	sf::Vector2f origin(0, bounds.size.y/2);
	sprite->setOrigin(origin);
	sprite->setPosition(currentPosition);
	sf::Angle initialAngle = sf::degrees(0.f);
	sprite->setRotation(initialAngle);
	sprite->setPosition(currentPosition);
}
//void Projectile::handleCollision();
void Projectile::setPosition(sf::Vector2f) {if (sprite) sprite->setPosition(currentPosition); }
void Projectile::travel(float deltaTime){
	currentPosition += -direction * pdata_.speed * deltaTime;
	setPosition(currentPosition);
	float angle = std::atan2(direction.y, direction.x) * 180.f / 3.14159f;
	sf::Angle aimedDir = sf::degrees(angle+180);
	if (sprite) sprite->setRotation(aimedDir);
}
void Projectile::draw(sf::RenderWindow& window) { window.draw(*sprite); }
void Projectile::handleCollisions(Entity& enemy, Player& player, std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen) {
	if (sprite->getGlobalBounds().findIntersection(enemy.getGlobalBounds())) {
		if (enemy.getHitTimer() > 0.f) return;

		enemy.knockback(player.getCurrentPositionX(), player.getCurrentPositionY());

		// calc damage to enemy
		float rawDamage = (player.getAttackPower() + player.getEquippedWeapon()->getAttackPower() + getAttackPower()) * dmgVariance(gen);
		bool isCrit = (player.getCritRate() + player.getEquippedWeapon()->getCrit() + getCrit() ) > +critChance(gen);
		if (isCrit) rawDamage *= 2.f;
		enemy.takeDamage(rawDamage);

		// push damage number
		int damageDealt = std::max(0.f, rawDamage - enemy.getDefensePower());
		dmgList.push_back(std::make_unique<damageNumbers>(damageDealt, isCrit, enemy.getCurrentPositionX(), enemy.getCurrentPositionY(), font));

		enemy.setHitTimer(enemy.getHitCooldown());
	}

}
void Projectile::update(float deltaTime) {
	travel(deltaTime);
	lifetimeTimer += deltaTime;

}




/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Base Weapon Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
Weapon::Weapon(weaponType wtype_, float x, float y) :wtype_(wtype_), wdata_(weaponDatabase.at(wtype_) ), currentPosition(x,y)
{
	if (!texture.loadFromFile(wdata_.textureFilePath)) std::cerr << "Failed to load texture: " << wdata_.textureFilePath << std::endl;
	sprite = std::make_unique<sf::Sprite>(textureManager::get(wdata_.textureFilePath));		// construct the sprite with the loaded texture
	sprite->setScale(wdata_.scaleFactors);															// adjust scale as needed
	sf::FloatRect bounds = sprite->getLocalBounds();
	sf::Vector2f origin(bounds.size.x, bounds.size.y);
	sprite->setOrigin(origin);
	sprite->setPosition(currentPosition);
	sf::Angle initialAngle = sf::degrees(0.f);
	sprite->setRotation(initialAngle);																// initial rotation

	aimTriangle.setPointCount(3);																// 3 points for a triangle
	aimTriangle.setPoint(0, sf::Vector2f(0.f, -20.f));									// tip of the triangle
	aimTriangle.setPoint(1, sf::Vector2f(-10.f, 10.f));									// bottom left
	aimTriangle.setPoint(2, sf::Vector2f(10.f, 10.f));									// bottom right
	aimTriangle.setFillColor(sf::Color::Red);														// choose color
}
void Weapon::draw(sf::RenderWindow& window) {
	if (isVisible) window.draw(*sprite); 
	window.draw(aimTriangle);
	for (auto& proj : spawnedProjectiles) proj->draw(window);
}
void Weapon::setPosition(const sf::Vector2f& position) { 
	currentPosition = position;
	if (sprite) { sprite->setPosition(currentPosition); }
}
void Weapon::attack(sf::Vector2f mousePos, sf::Vector2f ownerPos) {/*nothing*/ }
void Weapon::update(float deltaTime, sf::Vector2f mousePos, sf::Vector2f ownerPos) {/*nothing*/ }
void Weapon::updateAimIndicator(float deltaTime, sf::Vector2f mousePos, sf::Vector2f ownerPos) {

	sf::Vector2f dir = ownerPos - mousePos;								// get player to mouse dir vector
	float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);
	if (length != 0.f) dir /= length;									// normalize
	float maxOffset = 120.f;											// distance from player center
	//float offsetDistance = maxOffset;									// use whatever's lowest between this range
	aimTriangle.setPosition(ownerPos + -dir * maxOffset);		// set pos near player in direction of cursor

	//handle sword angle
	float angle = std::atan2(dir.y, dir.x) * 180.f / 3.14159f;	// get angle from dir vector
	sf::Angle aim = sf::degrees(angle-90.f);							// convert sf::Angle
	aimTriangle.setRotation(aim);

}
void Weapon::handleCollisions(Entity& enemy, Player& player, std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen){
	if (isVisible && sprite->getGlobalBounds().findIntersection(enemy.getGlobalBounds() )) {
		if (enemy.getHitTimer() > 0.f) return;

		enemy.knockback(player.getCurrentPositionX(), player.getCurrentPositionY());

		// calc damage to enemy
		float rawDamage = (player.getAttackPower() + getAttackPower())* dmgVariance(gen);
		bool isCrit = ( player.getCritRate() + getCrit() ) > +critChance(gen);
		if (isCrit) rawDamage *= 2.f;
		enemy.takeDamage(rawDamage);
		
		// push damage number
		int damageDealt = std::max(0.f, rawDamage - enemy.getDefensePower());
		dmgList.push_back(std::make_unique<damageNumbers>(damageDealt, isCrit, enemy.getCurrentPositionX(), enemy.getCurrentPositionY(), font));

		enemy.setHitTimer(enemy.getHitCooldown());
	}

}
void Weapon::handleHolding(sf::Vector2f mousePos, sf::Vector2f ownerPos) {

	// handle wpn pos
	sf::Vector2f dir = ownerPos - mousePos;													// get player to mouse dir vector
	float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);
	if (length != 0.f) dir /= length;															// normalize
	float maxOffset = 100.f;																	// distance from player center
	//float offsetDistance = std::min(length, maxOffset);								// use whatever's lowest between this range
	sf::Vector2f wpnPos = ownerPos + -dir * maxOffset;									// set pos near player in direction of cursor
	setPosition(wpnPos);

	//handle sword angle
	float angle = std::atan2(dir.y, dir.x) * 180.f / 3.14159f;							// get angle from dir vector
	sf::Angle aim = sf::degrees(angle - 45);														// convert sf::Angle
	if (!isAttacking) { sprite->setRotation(aim); }
}



/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// MeleeWpn Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
MeleeWpn::MeleeWpn(weaponType wtype_, float x, float y) : Weapon(wtype_, x, y) {/*same as Weapon*/ }
void MeleeWpn::startSwing(const sf::Vector2f& mousePos, const sf::Vector2f& ownerPos) 
{
	if (isAttacking) return;																	// already attacking, ignore new swing command
	sf::Vector2f attackDirection = ownerPos - mousePos;											// extract direction vector

	// calculate swing path angles
	float angle = std::atan2(attackDirection.y, attackDirection.x) * 180.f / 3.14159f;	// convert to degrees
	wpnVars.aim = sf::degrees(angle);															// convert to SFML Angle
	upperAngle = wpnVars.aim + sf::degrees(45.f);											// upper bound of swing
	lowerAngle = wpnVars.aim - sf::degrees(90.f);											// lower bound of swing	
	
	wpnVars.atkClock.restart();
	isAttacking = true;
	isVisible = true;
}
void MeleeWpn::updateSwing() 
{
	if (!isAttacking) return;																	// not attacking, nothing to update

	// update remaining attack duration
	sf::Time elapsed = wpnVars.atkClock.getElapsedTime();										// get time since start of attack
	float progress = elapsed.asSeconds() / wdata_.useRate;							// measure time relative to useRate

	if (progress >= 1) { isAttacking = false; isVisible = false; return; }											// when time elapsed reaches useRate, stop

	sf::Angle currentAngle = upperAngle +														// interpolate angle based on progress
		(lowerAngle - upperAngle) * progress;													// interpolate angle based on progress
	if (sprite) { sprite->setRotation(currentAngle); }											// set weapon rotation
}
void MeleeWpn::attack(sf::Vector2f mousePos, sf::Vector2f ownerPos) { startSwing(mousePos, ownerPos);}

void MeleeWpn::update(float deltaTime, sf::Vector2f mousePos, sf::Vector2f ownerPos) {
	handleHolding(mousePos, ownerPos);
	updateAimIndicator( deltaTime,  mousePos,  ownerPos);
	updateSwing();
}


/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// ProjectileWpn Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
ProjectileWpn::ProjectileWpn(weaponType wtype_, float x, float y) : Weapon(wtype_, x, y) {
	sf::FloatRect bounds = sprite->getLocalBounds();
	sf::Vector2f origin(0, bounds.size.y);
	sprite->setOrigin(origin);
	sf::Angle initialAngle = sf::degrees (- 145.f);
	sprite->setRotation(initialAngle);	
	
	 }
void ProjectileWpn::attack(sf::Vector2f mousePos, sf::Vector2f ownerPos) { shoot(mousePos, ownerPos); }
void ProjectileWpn::shoot(const sf::Vector2f& mousePos, const sf::Vector2f& ownerPos)
{
	if (isAttacking) return;																	// already attacking, ignore new shoot command
	sf::Vector2f attackDirection = ownerPos - mousePos;											// extract direction vector

	float angle = std::atan2(attackDirection.y, attackDirection.x) * 180.f / 3.14159f;			// convert to degrees
	wpnVars.aim = sf::degrees(angle-135);															// snapshot aim
												
	// construct projectile here and make it travel
	spawnedProjectiles.push_back(std::make_unique<Projectile>(projectileType::woodArrow, ownerPos, attackDirection));

	wpnVars.atkClock.restart();
	isAttacking = true;
	isVisible = true;
}
void ProjectileWpn::updateShoot(sf::Vector2f mousePos, sf::Vector2f playerPosition)
{
	if (!isAttacking) return;																	// if currently not attacking, do not proceed

	// update remaining attack duration
	sf::Time elapsed = wpnVars.atkClock.getElapsedTime();										// get time since start of attack
	float progress = elapsed.asSeconds() / wdata_.useRate;							// measure time relative to useRate

	if (progress >= 1) { isAttacking = false; isVisible = false; return; }						// reset when elapsed time exceeds useRate
}
void ProjectileWpn::handleHolding(sf::Vector2f mousePos, sf::Vector2f ownerPos) {
	

	// handle wpn pos
	sf::Vector2f dir = ownerPos - mousePos;													// get player to mouse dir vector
	float length = std::sqrt(dir.x * dir.x + dir.y * dir.y);								//get magnitude of dir vect
	if (length != 0.f) dir /= length;															// normalize using vector and magnitude
	float maxOffset = 100.f;																	// distance from player center
	//float offsetDistance = std::min(length, maxOffset);								// use whatever's lowest between this range
	sf::Vector2f wpnPos = ownerPos + -dir * maxOffset;									// set pos near player in direction of cursor
	
											// get angle from dir vector (convert to sf::Agnle)
	if (isAttacking) {
		setPosition(ownerPos);
		if (sprite) sprite->setRotation(wpnVars.aim);
	}

}
void ProjectileWpn::update(float deltaTime, sf::Vector2f mousePos, sf::Vector2f ownerPos) {
	
	updateAimIndicator(deltaTime, mousePos, ownerPos);
	updateShoot(mousePos, ownerPos);
	handleHolding(mousePos, ownerPos);
	
	
}
void ProjectileWpn::handleCollisions(Entity& enemy, Player& player, std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen) {

}