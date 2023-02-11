//
// Created by chris on 21.11.2022.
//

#ifndef CPP_METROIDVANIA_TEXTUREMANAGER_H
#define CPP_METROIDVANIA_TEXTUREMANAGER_H

#include "SFML/Graphics.hpp"
#include <filesystem>
#include <iostream>
#include <map>
#include <string>
#include <utility>

class TextureManager {
  private:
    std::map<std::string, std::shared_ptr<sf::Texture>> textures;
    std::string resourcesPath;
    std::shared_ptr<sf::Texture> loadFromFile(std::string file);
    std::string getFullPath(std::string file);

  public:
    explicit TextureManager(std::string path) {resourcesPath = std::move(path);};
    bool existTexture(std::string file);
    std::shared_ptr<sf::Texture> getTexture(std::string file);
    void setResourcesPath(std::string path) {resourcesPath = std::move(path); };
    std::shared_ptr<sf::Texture> loadTexture(std::string file);
};

#endif // CPP_METROIDVANIA_TEXTUREMANAGER_H
