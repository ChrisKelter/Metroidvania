//
// Created by chris on 21.11.2022.
//

#include "TextureManager.h"

bool TextureManager::existTexture(std::string file)
{
    if (auto search = textures.find(file); search != textures.end())
    {
        return true;
    }
    return false;
    // cpp 20: return textures.contains(file);
}

std::string TextureManager::getFullPath(std::string file)
{
    return  resourcesPath + "/" + file;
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
    if (existTexture(file)) {
        return textures.at(file);
    }

    return loadFromFile(file);
}


