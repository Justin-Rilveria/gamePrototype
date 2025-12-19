#include "textureManager.h"
#include <iostream>

sf::Texture& textureManager::get(const std::string& path) {
    // static map lives inside the function
    static std::unordered_map<std::string, sf::Texture> textures;

    auto it = textures.find(path);
    if (it != textures.end()) {
        // texture already loaded
        return it->second;
    }

    // load texture for the first time
    sf::Texture& tex = textures[path];
    if (!tex.loadFromFile(path)) {
        std::cerr << "Failed to load texture: " << path << std::endl;
    }
    return tex;
}
