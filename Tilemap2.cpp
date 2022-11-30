//
// Created by chris on 29.11.2022.
//

#include "Tilemap2.h"
Tilemap2::Tilemap2(const std::string& resourcesPath, const std::string& path, const std::string& projectFileName) : resourcesPath(resourcesPath), path(path), projectFileName(projectFileName) {
    // load project
    project.loadFromFile(resourcesPath + "/" + path + "/" + projectFileName);

    // load world
    const ldtk::World &world = project.getWorld();
    std::cout << world.allLevels().size() << std::endl;

    const ldtk::Level &level = world.getLevel(0);

    for (const ldtk::Layer &layer : level.allLayers()) {
        if (!layer.hasTileset()) {
            continue ;
        }

        for (const auto& tile : layer.allTiles()) {
            TextureTile newTile{
                sf::Vector2f{static_cast<float>(tile.getPosition().x), static_cast<float>(tile.getPosition().y)},
                sf::Vector2f{static_cast<float>(tile.getTextureRect().width), static_cast<float>(tile.getTextureRect().height)},
                sf::IntRect{tile.getTextureRect().x, tile.getTextureRect().y, tile.getTextureRect().width, tile.getTextureRect().height},
                layer.hasTileset() ? path + "/" + layer.getTileset().path : "",
                sf::Vector2<bool>{tile.flipX, tile.flipY}
            };

            if (textureTiles.contains(tile.layer->getName())) {
                textureTiles.at(tile.layer->getName()).push_back(newTile);
            } else {
                textureTiles.insert(std::pair(tile.layer->getName(), std::vector<TextureTile>{newTile}));
            }
        }
    }

}