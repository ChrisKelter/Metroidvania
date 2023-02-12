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

struct TextureEntity {
    std::string name;
    sf::Vector2f position;
    sf::Vector2f size;
    sf::IntRect textureRect;
    std::string texture;
    sf::Vector2<bool> flip;
    ColliderType colliderType;
    std::string iid;
    std::map<std::string, std::string> fields{};
    bool containsField(const std::string& key);
};

struct ShapeEntity {
    std::string name;
    std::string instanceId;
    sf::Vector2f position;
    sf::Vector2f size;
    std::map<std::string, std::string> fields{};
};

class Tilemap {
  private:
    std::string resourcesPath;
    std::string path;
    std::string projectFileName;
    ldtk::Project project{};
    std::map<std::string, std::vector<TextureTile>> textureTiles{};
    std::map<std::string, std::vector<TextureEntity>> textureEntities{};
    std::map<std::string, std::vector<ShapeEntity>> shapeEntities{};
    sf::Vector2i levelSize{};
    int level = 0;
    std::string music;
    // func
    void addTextureEntityToMap(const std::string& layer, TextureEntity& textureEntity);
    void addTextureEntity(const std::string&  layer, const ldtk::Entity& entity);
    static ColliderType getColliderType(const std::string& entityName);
    static void addFieldsToEntity(const ldtk::Entity& entity, TextureEntity& textureEntity);
    void addShapeEntity(const std::string& layer, const ldtk::Entity& entity);
    static void addFieldsToEntity(const ldtk::Entity& entity, ShapeEntity& textureEntity);
    void addShapeEntityToMap(const std::string& layer, ShapeEntity& shapeEntity);
    void addTextureTile(const ldtk::Layer& layer, const ldtk::Tile &tile);
    void addTextureTileToMap(const std::string& layer, TextureTile& textureTile);
    static bool hasField(const ldtk::Entity& entity, const std::string& field);

  public:
    Tilemap(const std::string &resourcesPath, const std::string &path, const std::string &projectFileName);
    void setLevel(int level);
    void setLevel(std::string iid);
    void getEntityStates(const ldtk::Layer &layer);
    std::map<std::string, std::vector<TextureTile>> getTextureTiles() { return textureTiles; };
    sf::Vector2i getLevelSize() { return levelSize; };
    static ColliderType getColliderType(const ldtk::Layer &layer, const ldtk::Tile &tile);
    std::vector<ShapeEntity> getShapeEntities(const std::string& layer);
    std::vector<ShapeEntity> getShapeEntities(const std::string& layer, const std::string& name);
    std::vector<TextureEntity> getTextureEntities(const std::string& layer);
    std::vector<TextureEntity> getTextureEntities(const std::string& layer, const std::string& name);
    int getLevel() {return level;};
    std::string getMusic();

};

#endif // CPP_METROIDVANIA_TILEMAP_H
