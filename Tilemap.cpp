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

    // reset each map
    textureTiles.clear();
    shapeEntities.clear(); // TODO: might be a memory leak

    // load world
    const ldtk::World &world = project.getWorld();

    const ldtk::Level &currentLevel = world.getLevel(level);
    levelSize = sf::Vector2i{currentLevel.size.x, currentLevel.size.y};

    for (const ldtk::Layer &layer : currentLevel.allLayers()) {
        for (const auto &entity : layer.allEntities()) {
            if (!entity.hasSprite()) {
                // if no sprite -> assumption it is a shape
                addShapeEntity(layer.getName(), entity);
                continue;
            }
            ColliderType colliderType = ColliderType::none;

            TextureTile newTile{sf::Vector2f{static_cast<float>(entity.getPosition().x + entity.getPivot().x),
                                             static_cast<float>(entity.getPosition().y + entity.getPivot().y)},
                                sf::Vector2f{static_cast<float>(entity.getTextureRect().width),
                                             static_cast<float>(entity.getTextureRect().height)},
                                sf::IntRect{entity.getTextureRect().x, entity.getTextureRect().y,
                                            entity.getTextureRect().width, entity.getTextureRect().height},
                                entity.hasSprite() ? path + "/" + entity.getTexturePath() : "",
                                sf::Vector2<bool>{false, false},
                                colliderType};

            if (auto search = textureTiles.find(layer.getName()); search != textureTiles.end()) {
                textureTiles.at(layer.getName()).push_back(newTile);
            } else {
                textureTiles.insert(std::pair(layer.getName(), std::vector<TextureTile>{newTile}));
            }
        }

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

void Tilemap::addShapeEntity(const std::string& layer, const ldtk::Entity& entity)
{
    if (auto search = shapeEntities.find(layer); search != shapeEntities.end()) {
        // there exist a ShapeEntity element for the layer

        auto &eLayer = shapeEntities.at(layer);
        eLayer.add(entity.getName(), entity.iid.str());

    } else {
        ShapeEntity shapeEntity{};
        shapeEntity.add(entity.getName(), entity.iid.str());
        shapeEntities.insert(std::pair{layer, shapeEntity});
    }
}

const ldtk::Entity& Tilemap::getEntityShape(const std::string& layer, const std::string& entityIid) {
    // load world
    const ldtk::World &world = project.getWorld();

    const ldtk::Level &currentLevel = world.getLevel(level);
    const ldtk::Layer &ldtkLayer = currentLevel.getLayer(layer);

    return ldtkLayer.getEntity(ldtk::IID(entityIid));
}

std::vector<std::string> Tilemap::getEntityShapeIds(const std::string& layer, const std::string& name) {
    auto entityMap = shapeEntities.at(layer);
    return entityMap.iids.at(name);
}

std::vector<std::string> Tilemap::getEntityShapeNames(const std::string& layer) {
    auto entityMap = shapeEntities.at(layer);

    std::vector<std::string> keys{};
    for(auto & e : entityMap.iids) {
        keys.push_back(e.first);
    }
    return keys;
}

void Tilemap::getEntityStates(const ldtk::Layer &layer)
{
    for (const auto &door : layer.getEntitiesByName("Door")) {
        const auto &field = door.get().getField<ldtk::EntityRef>("Link");

        if (!field.is_null()) {
            std::cout << "Field has value" << std::endl;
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

sf::Vector2f Tilemap::intPointToVector2f(ldtk::IntPoint point)
{
    return {
        (float )point.x,
        (float )point.y
    };
}



// +++++++++++++
void ShapeEntity::add(const std::string& entityName, const std::string& iid)
{
    auto it = iids.find(entityName);
    if(it != iids.end())
    {
        // el found
        iids.at(entityName).push_back(iid);
    }

    else {
        // el not found
        iids.insert(std::pair(entityName, std::vector<std::string>{iid}));
    }
}