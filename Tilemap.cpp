//
// Created by chris on 29.11.2022.
//

#include "Tilemap.h"
#include "components/components.h"
Tilemap::Tilemap(const std::string &resourcesPath, const std::string &path, const std::string &projectFileName)
    : resourcesPath(resourcesPath), path(path), projectFileName(projectFileName)
{
    // load _project
    project.loadFromFile(resourcesPath + "/" + path + "/" + projectFileName);
}
void Tilemap::setLevel(int newLevel)
{
    this->level = newLevel;

    // load world
    const ldtk::World &world = project.getWorld();

    const ldtk::Level &currentLevel = world.getLevel(level);
    levelSize = sf::Vector2i{currentLevel.size.x, currentLevel.size.y};

    for (const ldtk::Layer &layer : currentLevel.allLayers()) {
        if (!layer.hasTileset()) {
            continue;
        }

        for (const auto &tile : layer.allTiles()) {
            ColliderType colliderType = getColliderType(layer, tile);
            TextureTile newTile{
                sf::Vector2f{static_cast<float>(tile.getPosition().x), static_cast<float>(tile.getPosition().y)},
                sf::Vector2f{static_cast<float>(tile.getTextureRect().width),
                             static_cast<float>(tile.getTextureRect().height)},
                sf::IntRect{tile.getTextureRect().x, tile.getTextureRect().y, tile.getTextureRect().width,
                            tile.getTextureRect().height},
                layer.hasTileset() ? path + "/" + layer.getTileset().path : "",
                sf::Vector2<bool>{tile.flipX, tile.flipY},
                colliderType};

            if (auto search = textureTiles.find(tile.layer->getName()); search != textureTiles.end()) {
                textureTiles.at(tile.layer->getName()).push_back(newTile);
            } else {
                textureTiles.insert(std::pair(tile.layer->getName(), std::vector<TextureTile>{newTile}));
            }
        }
    }
}

ColliderType Tilemap::getColliderType(const ldtk::Layer &layer, const ldtk::Tile &tile)
{
    const auto pos = tile.getGridPosition();
    const auto value = layer.getIntGridVal(pos.x, pos.y).value;

    switch (value) {
    case 1:
    case 3:
        return ColliderType::ground;
    case 2:
        return ColliderType::ladder;
    default:
        return ColliderType::none;
    }
}
