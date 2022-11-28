//
// Created by chris on 21.11.2022.
//

#include "TextureManager.h"

bool TextureManager::existTexture(std::string file)
{
    return textures.contains(file);
}

std::string TextureManager::getFullPath(std::string file)
{
    return  resourcesPath + std::filesystem::path::preferred_separator + file;
}

std::shared_ptr<sf::Texture> TextureManager::loadFromFile(std::string file)
{
    textures.insert(std::make_pair(file, std::make_shared<sf::Texture>()));
    auto texture = textures.at(file);
    (*texture).loadFromFile(getFullPath(file));
    return texture;
}

std::shared_ptr<sf::Texture> TextureManager::getTexture(std::string file)
{
    return textures.at(file);
}

std::shared_ptr<sf::Texture> TextureManager::loadTexture(std::string file)
{
    if (textures.contains(file)) {
        return textures.at(file);
    }

    return loadFromFile(file);
}


