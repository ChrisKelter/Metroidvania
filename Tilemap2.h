//
// Created by chris on 29.11.2022.
//

#ifndef CPP_METROIDVANIA_TILEMAP2_H
#define CPP_METROIDVANIA_TILEMAP2_H

#include "LDtkLoader/Project.hpp"
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <string>
#include <SFML/Graphics/Rect.hpp>

struct TextureTile {
    sf::Vector2f position;
    sf::Vector2f size;
    sf::IntRect textureRect;
    std::string texture;
    sf::Vector2<bool> flip;
};

class Tilemap2 {
  private:
    std::string resourcesPath;
    std::string path;
    std::string projectFileName;
    ldtk::Project project{};
    std::map<std::string, std::vector<TextureTile>> textureTiles{};

  public:
    Tilemap2(const std::string& resourcesPath, const std::string& path, const std::string& projectFileName);
    auto getTextureTiles() {return textureTiles;};
};

#endif // CPP_METROIDVANIA_TILEMAP2_H
