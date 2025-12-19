#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <unordered_map>

class textureManager {
public:
    // Get a reference to a texture by file path
    static sf::Texture& get(const std::string& path);
};
