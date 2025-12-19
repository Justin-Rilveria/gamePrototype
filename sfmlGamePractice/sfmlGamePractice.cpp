// main file

#include <SFML/Graphics.hpp>     // Include the SFML Graphics module
#include <iostream>              // For console output
#include <memory>                // For smart pointers
#include <algorithm>             // For std::remove_if
#include "Entity.h"              // Include the Entity header
#include "Weapon.h"              // add this so we can create/equip a Sword
#include "Item.h"                // Include the Item header

int main()
{
    /////////////////////////////////// //////////// ///////////////////////////////////
    /////////////////////////////////// //////////// ///////////////////////////////////
    ///////////////////////////////////     Setup      ///////////////////////////////////
    /////////////////////////////////// //////////// ///////////////////////////////////
    /////////////////////////////////// //////////// ///////////////////////////////////

    unsigned int width = 1920;
    unsigned int height = 1080;

    sf::Vector2f scaleFactors(10.2f, 10.2f);
    sf::Font font("ARIAL.TTF");
    sf::RenderWindow window(sf::VideoMode({ width, height }), "SFML works!");

	// Use smart pointers for player, enemies, and items to manage memory automatically
    std::unique_ptr<Player> player = std::make_unique<Player>(entityType::player, 100.f, 100.f);
   player->equip(std::make_unique<MeleeWpn>(weaponType::Sword, player->getCurrentPosition().x, player->getCurrentPosition().y));
    //player->equip(std::make_unique<MeleeWpn>(weaponType::Sword, player->getCurrentPosition().x, player->getCurrentPosition().y));
    // create empty dyanamic list
    std::vector<std::unique_ptr<Enemy>> enemies; 
    std::vector<std::unique_ptr<Item>> items;
	std::vector< std::unique_ptr<damageNumbers>> dmgNumbersList;

	// Random number generation setup
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<float> xVariance(-1920.f*2, 1920.f* 2); // assuming window width
    std::uniform_real_distribution<float> yVariance(-1920.f * 2, 1920.f * 2); // assuming window height
    
    // Create enemies and items using smart pointers and add them to the vectors
	enemies.push_back(std::make_unique<Enemy>(entityType::skeleton, xVariance(gen), yVariance(gen)));
    
	// Load background texture and create sprite
    sf::Texture backgroundTexture;
    if (!backgroundTexture.loadFromFile("Images/background.jpg")) std::cerr << "Failed to load Images/background.jpg\n";
    sf::Sprite backgroundSprite(backgroundTexture);
    backgroundSprite.setScale(scaleFactors);
    sf::View camera(sf::FloatRect({0.f, 0.f}, { 2*1920.f, 2*1080.f }));
    sf::Clock clock;
    /////////////////////////////////// //////////// ///////////////////////////////////
    /////////////////////////////////// //////////// ///////////////////////////////////
    /////////////////////////////////// End Setup    ///////////////////////////////////
    /////////////////////////////////// //////////// ///////////////////////////////////
    /////////////////////////////////// //////////// ///////////////////////////////////

     /////////////////////////////////// //////////// ///////////////////////////////////
     /////////////////////////////////// //////////// ///////////////////////////////////
     /////////////////////////////////// Game Loop    ///////////////////////////////////
     /////////////////////////////////// //////////// ///////////////////////////////////
     /////////////////////////////////// //////////// ///////////////////////////////////

    while (window.isOpen())
    {
        // Update time
        sf::Time deltaTime = clock.restart();
        float dt = deltaTime.asSeconds();
		
        while (const std::optional<sf::Event> event = window.pollEvent()) /**/ if (event->is<sf::Event::Closed>()) window.close();      // Handle events
        window.clear();                                                                                                                 // Render
        
       /////////////////////////////////// //////////// ///////////////////////////////////
       /////////////////////////////////// //////////// ///////////////////////////////////
       /////////////////////////////////// Update Game Logic //////////////////////////////
       /////////////////////////////////// //////////// ///////////////////////////////////
       /////////////////////////////////// //////////// ///////////////////////////////////

        // Check collision between each enemy and player attack and handle damage

        auto& projectiles = player->getEquippedWeapon()->getSpawnedProjectiles();
        for (auto& proj : projectiles) {
            proj->update(dt);  // move the projectile
            for (auto& enemy : enemies) {
                proj->handleCollisions(*enemy, *player, dmgNumbersList, font, gen);
            }
        }

        for (auto& enemy : enemies) {
            if (player->getGlobalBounds().findIntersection(enemy->getGlobalBounds())) /**/ player->handleHitBy(*enemy, dmgNumbersList, font, gen);
            if (player->getEquippedWeapon()->getGlobalBounds().findIntersection(enemy->getGlobalBounds())) /**/ player->handleWeaponCollisions(*enemy, dmgNumbersList, font, gen);
            enemy->update(dt, *player);   
        }
            
        player->update(dt, window);

		// Remove expired damage numbers, items, and enemies
        dmgNumbersList.erase( std::remove_if(dmgNumbersList.begin(), dmgNumbersList.end(), [](auto& dmgNum) { return dmgNum->getLifetimeTimer() >= dmgNum->getLifetime(); }), dmgNumbersList.end());
        items.erase(std::remove_if(items.begin(), items.end(), [](auto& item) { return item->getIsCollected(); }), items.end());
        enemies.erase(std::remove_if(enemies.begin(), enemies.end(), [](auto& enemy) { return enemy->getHealth() <= 0; }), enemies.end());
        player->getEquippedWeapon()->getSpawnedProjectiles().erase(
            std::remove_if(player->getEquippedWeapon()->getSpawnedProjectiles().begin(), player->getEquippedWeapon()->getSpawnedProjectiles().end(),
                [](const std::unique_ptr<Projectile>& p) { return p->getLifetimeTimer() >= p->getLifetime(); }),
            player->getEquippedWeapon()->getSpawnedProjectiles().end());
		// Spawn new enemies if below threshold
        if (enemies.size() < 5) {

            sf::Vector2f playerPos = player->getCurrentPosition();
            float spawnBuffer = 2160.f;

            // Spawn i number of enemies at random locations around player
			for (int i = 0; i < 1000; ++i) { 
                float spawnX = xVariance(gen) + player->getCurrentPositionX();
                float spawnY = yVariance(gen) + player->getCurrentPositionY();
                float dx = playerPos.x - spawnX;
                float dy = playerPos.y - spawnY;
                float distance = std::sqrt(dx * dx + dy * dy);

                if (distance >= spawnBuffer) enemies.push_back(std::make_unique<Enemy>(/*entityType::skeleton,*/static_cast<entityType>(i % 6), spawnX, spawnY));
                else enemies.push_back(std::make_unique<Enemy>(/*entityType::skeleton,*/static_cast<entityType>(i % 6), player->getCurrentPositionX() + spawnBuffer, player->getCurrentPositionY() + spawnBuffer));
            }
        }

        /////////////////////////////////// //////////// ///////////////////////////////////
        /////////////////////////////////// //////////// ///////////////////////////////////
        /////////////////////////////////// End Game Logic /////////////////////////////////
        /////////////////////////////////// //////////// ///////////////////////////////////
        /////////////////////////////////// //////////// ///////////////////////////////////
        // 
        // 
        // 
        // 
        // 
        /////////////////////////////////// //////////// ///////////////////////////////////
        /////////////////////////////////// //////////// ///////////////////////////////////
        /////////////////////////////////// Draw Everything ////////////////////////////////
        /////////////////////////////////// //////////// ///////////////////////////////////
        /////////////////////////////////// //////////// ///////////////////////////////////
        window.draw(backgroundSprite);
        window.setView(camera);
        camera.setCenter(player->getCurrentPosition());
        
        player->draw(window);
        for (auto& enemy : enemies) enemy->draw(window);
        for (auto& item : items) item->draw(window);
        for (auto& dmgNum : dmgNumbersList) {
			dmgNum->spawnDamageNumber(dmgNum->getDamage(), dmgNum->getPositionX(), dmgNum->getPositionY(), dt);
            dmgNum->draw(window);
        }


        window.display();
		//////////////////////////// End Draw everything ////////////////////////////
	}   ////////////////////////////  End Game loop ////////////////////////////
    return 0;
}