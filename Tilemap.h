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

struct ShapeEntity {
    std::map<std::string, std::vector<std::string>> iids;
    void add(const std::string& entityName, const std::string& iid);
    void clear() {iids.clear();}
};

class Tilemap {
  private:
    std::string resourcesPath;
    std::string path;
    std::string projectFileName;
    ldtk::Project project{};
    std::map<std::string, std::vector<TextureTile>> textureTiles{};
    std::map<std::string, ShapeEntity> shapeEntities{};
    sf::Vector2i levelSize{};
    int level = 0;
    // func
    void addShapeEntity(const std::string& layer, const ldtk::Entity& entity);

  public:
    Tilemap(const std::string &resourcesPath, const std::string &path, const std::string &projectFileName);
    void setLevel(int level);
    void getEntityStates(const ldtk::Layer &layer);
    std::map<std::string, std::vector<TextureTile>> getTextureTiles() { return textureTiles; };
    sf::Vector2i getLevelSize() { return levelSize; };
    static ColliderType getColliderType(const ldtk::Layer &layer, const ldtk::Tile &tile);
    const ldtk::Entity& getEntityShape(const std::string& layer, const std::string& entityIid);
    std::vector<std::string> getEntityShapeNames(const std::string& layer);
    std::vector<std::string> getEntityShapeIds(const std::string& layer, const std::string& name);
    static sf::Vector2f intPointToVector2f(ldtk::IntPoint point);
};

#endif // CPP_METROIDVANIA_TILEMAP_H
