//
// Created by chris on 29.11.2022.
//

#ifndef CPP_METROIDVANIA_TILEMAP_H
#define CPP_METROIDVANIA_TILEMAP_H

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

class Tilemap {
  private:
    std::string _resourcesPath;
    std::string _path;
    std::string _projectFileName;
    ldtk::Project _project{};
    std::map<std::string, std::vector<TextureTile>> _textureTiles{};
    sf::Vector2i _levelSize{};
    int _level = 0;

  public:
    Tilemap(const std::string& resourcesPath, const std::string& path, const std::string& projectFileName);
    void setLevel(int level);
    std::map<std::string, std::vector<TextureTile>> getTextureTiles() {return _textureTiles;};
    sf::Vector2i getLevelSize() {return _levelSize * 1;};
};

#endif // CPP_METROIDVANIA_TILEMAP_H
