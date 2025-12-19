//header file for entity

#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <random>						// For random number generation
#include "entityTypes.h"
#include <vector>						// for weapon collision helper signature

#include "damageNumber.h"
#include "GameUtils.h"



class Weapon;							// forward declare Weapon so we can keep pointer here without including Weapon.h (avoid cycles)
struct PlayerInputs {
	sf::Vector2i mousePixel;
	sf::Vector2i mousePos;
	sf::Vector2f mouseWorld;
	sf::Vector2f worldPos;
	float dirX = 0;
	float dirY = 0;
	bool isAttacking = false;
};			



/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Entity Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
class Entity{
protected:
	sf::Texture texture;				// texture must outlive the sprite
	std::unique_ptr<sf::Sprite> sprite; // change from sf::Sprite to pointer

	entityType type;
	entityStats stats;					// int hp, atk, def, spd, crit, scale, textureFilePath;
	float hitCooldown = 0.175f;			// invulnerability time (s)
	float hitTimer = 0.f;				// seconds
	float knockbackForce = 200.f;		// adjust as needed
	
	sf::Vector2f currentPosition;
	
	static int enemyDefeatedCount;		// static member to track defeated enemies
public:
	//------------------------------------ Cons/Dest ------------------------------------//
	explicit Entity(entityType type, float x, float y); // Explicit for single-argument constructor
	~Entity();

	//------------------------------------ Getters/Setters ------------------------------------//
	// stats
	int getHealth() const;
	int getAttackPower() const;
	int getDefensePower() const;
	float getHitCooldown() const;
	float getHitTimer() const;
	float setHitTimer(float time);
	float getCritRate() const;

	// position
	float getCurrentPositionX() const;
	float getCurrentPositionY() const;
	sf::Vector2f getCurrentPosition() const;
	
	//------------------------------------ Methods ------------------------------------//
	virtual void takeDamage(int damage);						// virtual for Player game over override
	virtual void move(float dirX, float dirY, float deltaTime); //virtual for Player override
	virtual void update(float deltaTime);						// virtual since this method contains a virtual method
	virtual void draw(sf::RenderWindow& window);
	void knockback(float forceX, float forceY);
	void handleBlinkingEffect();
	virtual void handleHitBy(Entity& entity, std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen); 
	
	// Add this getter to allow access to the sprite's global bounds
	sf::FloatRect getGlobalBounds() const { return sprite ? sprite->getGlobalBounds() : sf::FloatRect(); }
};



/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Player Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
class Player : public Entity{	
private:
	std::unique_ptr<Weapon> equippedWeapon;

	
	
public: 	
	//------------------------------------ Cons/Dest ------------------------------------//
	explicit Player(entityType type, float x, float y); // if you want to customize constructor or members, must override
	//using Entity::Entity; // inherit constructor
	//~Player();

	//------------------------------------ Getters/Setters ------------------------------------//
	// stats     
	Weapon* getEquippedWeapon() { return equippedWeapon.get(); }
	void setAttackPower(int atk);
	void setDefensePower(int def);
	
	//sf::Vector2f getPosition() const;

	//------------------------------------ Methods ------------------------------------//
	void equip(std::unique_ptr<Weapon> newWeapon);
	void attack(sf::Vector2f mousePos, sf::Vector2f playerPosition);
	void takeDamage(int damage) override;
	PlayerInputs handleInputs(sf::RenderWindow& window);
	void update(float deltaTime, sf::RenderWindow& window );
	void draw(sf::RenderWindow& window) override;

	//void move(float dirX, float dirY, float deltaTime) override;
	// new helper to let the player forward weapon collision checks to the equipped weapon
	void handleWeaponCollisions(Entity& enemy,  std::vector<std::unique_ptr<damageNumbers>>& dmgList, sf::Font& font, std::mt19937& gen);

};



/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Enemy Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
class Enemy : public Entity
{private:
	sf::Vector2f vectorToPlayer;
public:
	//------------------------------------ Cons/Dest ------------------------------------//
	using Entity::Entity; // inherit constructor
	//~Enemy();

	//------------------------------------ Getters/Setters ------------------------------------//
	// stats
	void update(float deltaTime, Entity& player); // overload to chase player
	sf::Vector2f simpleChase(Entity& player);

	//------------------------------------ Methods ------------------------------------//
	
};



/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// Boss Class ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
/////////////////////////////////// //////////// ///////////////////////////////////
class Boss : public Entity
{
public:

	using Entity::Entity; // inherit constructor
	//~Boss();

};





