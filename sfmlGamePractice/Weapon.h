#pragma once
#include "projectileTypes.h"
#include <SFML/Graphics.hpp>
#include "weaponTypes.h"
#include <memory>

#include "GameUtils.h"
#include <random>
#include "damageNumber.h"

class Player;
class Entity;


struct WpnVars {
sf::Angle aim;
sf::Clock atkClock;	
};

class Projectile 
{

protected:
	sf::Texture texture;					// texture must outlive the sprite
	std::unique_ptr<sf::Sprite> sprite;		// change from sf::Sprite to pointer

	projectileType ptype_;
	projectileData pdata_;
	sf::Vector2f currentPosition;
	sf::Vector2f direction;

	float lifetime = 2.5f;
	float lifetimeTimer = 0.f;

public:
	Projectile(projectileType, const sf::Vector2f& startPos, sf::Vector2f dir);
	~Projectile() = default;

	void setPosition(sf::Vector2f pos);
	void travel(float deltaTime);
	void draw(sf::RenderWindow& window);
	//void handleCollision();
	void update(float deltaTime);
	float getLifetime() { return lifetime; }
	float getLifetimeTimer() { return lifetimeTimer; }
	void handleCollisions(Entity& enemy, Player& player, std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen);
	int getAttackPower() { return pdata_.attackPower; }
	float getCrit() { return pdata_.critRate; }
};

/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Base Weapon Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
///////////////////////////////s//// //////////// ///////////////////////////////////
class Weapon {
protected:
	
	sf::ConvexShape aimTriangle;
	
	
	sf::Texture texture;					// texture must outlive the sprite
	std::unique_ptr<sf::Sprite> sprite;		// change from sf::Sprite to pointer

	weaponType wtype_;
	weaponData wdata_;						//int attack, crit, useRate, scale, textureFilePath;
	WpnVars wpnVars;

	sf::Vector2f currentPosition;
	bool isAttacking = false;
	bool isVisible = false;

	std::vector<std::unique_ptr<Projectile>> spawnedProjectiles;
public:
	explicit Weapon(weaponType type, float x, float y);
	~Weapon() = default;

	void draw(sf::RenderWindow& window);
	void setPosition(const sf::Vector2f& position);
	virtual void update(float deltaTime, sf::Vector2f mousePos, sf::Vector2f playerPos);
	virtual void attack(sf::Vector2f mousePos, sf::Vector2f playerPosition);
	const int getAttackPower() { return wdata_.attackPower; }
	const float getCrit() { return wdata_.critRate; }

	virtual void handleCollisions(Entity& enemy, Player& player, std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen);
	virtual void handleHolding(sf::Vector2f mousePos, sf::Vector2f playerPos);
	void updateAimIndicator(float deltaTime, sf::Vector2f mousePos, sf::Vector2f ownerPos);
	std::vector<std::unique_ptr<Projectile>>& getSpawnedProjectiles() {	return spawnedProjectiles;}

	sf::FloatRect getGlobalBounds() const { return sprite ? sprite->getGlobalBounds() : sf::FloatRect(); }
};



/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Melee Wpn Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
class MeleeWpn : public Weapon {
protected:
	sf::Angle upperAngle;
	sf::Angle lowerAngle;
public:
	MeleeWpn(weaponType type, float x, float y);

	void startSwing(const sf::Vector2f& mousePos, const sf::Vector2f& ownerPos);
	void updateSwing();
	void attack(sf::Vector2f mousePos, sf::Vector2f playerPosition) override;
	void update(float deltaTime, sf::Vector2f mousePos, sf::Vector2f playerPos) override;
};

class Sword : public MeleeWpn {
protected:	
public:
	using MeleeWpn::MeleeWpn;
};



/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Projectile Wpn Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////

class ProjectileWpn : public Weapon {
protected:
public:
	ProjectileWpn(weaponType type, float x, float y);
	void shoot(const sf::Vector2f& mousePos, const sf::Vector2f& ownerPos);
	void attack(sf::Vector2f mousePos, sf::Vector2f playerPosition) override;
	void updateShoot(sf::Vector2f mousePos, sf::Vector2f playerPosition);
	void update(float deltaTime, sf::Vector2f mousePos, sf::Vector2f ownerPos);
	void handleHolding(sf::Vector2f mousePos, sf::Vector2f playerPos) override;
	void handleCollisions(Entity& enemy, Player& player, std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen) override;
};

class Bow : public ProjectileWpn {
protected:
public:
	using ProjectileWpn::ProjectileWpn;
	
};










