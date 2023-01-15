//
// Created by chris on 29.11.2022.
//

#ifndef CPP_METROIDVANIA_TILEMAP_H
#define CPP_METROIDVANIA_TILEMAP_H

#include "LDtkLoader/Project.hpp"
#include "components/components.h"
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <iostream>
#include <string>

struct TextureTile {
    sf::Vector2f position;
    sf::Vector2f size;
    sf::IntRect textureRect;
    std::string texture;
    sf::Vector2<bool> flip;
    ColliderType colliderType;
};

/*
struct CollisionTile {
    sf::Vector2f position;
    sf::Vector2f size;
    sf::IntRect textureRect;
    sf::Vector2<bool> flip;
};
*/

class Tilemap {
  private:
    std::string resourcesPath;
    std::string path;
    std::string projectFileName;
    ldtk::Project project{};
    std::map<std::string, std::vector<TextureTile>> textureTiles{};
    //std::map<std::string, std::vector<CollisionTile>> collisionTiles{};
    sf::Vector2i levelSize{};
    int level = 0;

  public:
    Tilemap(const std::string& resourcesPath, const std::string& path, const std::string& projectFileName);
    void setLevel(int level);
    void getEntityStates(const ldtk::Layer &layer); 
    std::map<std::string, std::vector<TextureTile>> getTextureTiles() {return textureTiles;};
    sf::Vector2i getLevelSize() {return levelSize;};
    static ColliderType getColliderType(const ldtk::Layer &layer, const ldtk::Tile &tile) ;
};

#endif // CPP_METROIDVANIA_TILEMAP_H
