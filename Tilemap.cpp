//
// Created by chris on 29.11.2022.
//

#include "Tilemap.h"

#include <utility>
#include "components/components.h"
Tilemap::Tilemap(const std::string &resourcesPath, const std::string &path, const std::string &projectFileName)
    : resourcesPath(resourcesPath), path(path), projectFileName(projectFileName)
{
    // load _project
    project.loadFromFile(resourcesPath + "/" + path + "/" + projectFileName);
}

void Tilemap::setLevel(std::string iid)
{
    // load world to get uid from level
    const ldtk::World &world = project.getWorld();
    const ldtk::Level &worldLevel = world.getLevel(ldtk::IID(std::move(iid)));
    setLevel(worldLevel.uid);
}

void Tilemap::setLevel(int newLevel)
{
    this->level = newLevel;

    // reset each map which contains elements of map
    textureTiles.clear();
    shapeEntities.clear();
    textureEntities.clear();

    // load world
    const ldtk::World &world = project.getWorld();

    const ldtk::Level &currentLevel = world.getLevel(level);
    levelSize = sf::Vector2i{currentLevel.size.x, currentLevel.size.y};
    music = currentLevel.getField<std::string>("music").value_or("none");

    for (const ldtk::Layer &layer : currentLevel.allLayers()) {
        for (const auto &entity : layer.allEntities()) {
            if (!entity.hasSprite()) {
                // if no sprite -> assumption it is a shape
                addShapeEntity(layer.getName(), entity);
                continue;
            }
            addTextureEntity(layer.getName(), entity);
        }

        if (!layer.hasTileset()) {
            continue;
        }

        for (const auto &tile : layer.allTiles()) {
            addTextureTile(layer, tile);
        }
    }
}

void Tilemap::addTextureTile(const ldtk::Layer& layer, const ldtk::Tile &tile) {
    ColliderType colliderType = getColliderType(layer, tile);
    sf::Vector2f position{
        (float )tile.getPosition().x,
        (float )tile.getPosition().y
    };
    sf::Vector2f size{
        (float )tile.getTextureRect().width,
        (float )tile.getTextureRect().height
    };

    sf::IntRect textureRect {
        tile.getTextureRect().x, tile.getTextureRect().y,
        tile.getTextureRect().width,tile.getTextureRect().height
    };


    TextureTile newTile{
        position,
        size,
        textureRect,
        layer.hasTileset() ? path + "/" + layer.getTileset().path : "",
        sf::Vector2<bool>{tile.flipX, tile.flipY},
        colliderType
    };
    addTextureTileToMap(layer.getName(), newTile);
}

void Tilemap::addTextureTileToMap(const std::string &layer, TextureTile &textureTile)
{
    if (auto search = textureTiles.find(layer); search != textureTiles.end()) {
        // there exist a TextureTile element for the layer
        auto &e = textureTiles.at(layer);
        e.push_back(textureTile);

    } else {
        // no TextureTile element for the layer exist
        textureTiles.insert(std::pair{layer, std::vector<TextureTile>{textureTile}});
    }
}

void Tilemap::addTextureEntity(const std::string& layer, const ldtk::Entity &entity)
{
    sf::IntRect textureRect{
        entity.getTextureRect().x, entity.getTextureRect().y,
        entity.getTextureRect().width, entity.getTextureRect().height
    };
    sf::Vector2f position{
        (float)entity.getPosition().x + entity.getPivot().x,
        (float)entity.getPosition().y + entity.getPivot().y
    };
    sf::Vector2f size{
        (float )entity.getTextureRect().width,
        (float )entity.getTextureRect().height
    };

    TextureEntity newEntity{
        entity.getName(),
        position,
        size,
        textureRect,
        entity.hasSprite() ? path + "/" + entity.getTexturePath() : "",
        sf::Vector2<bool>{false, false},
        getColliderType(entity.getName()),
        entity.iid.str()
    };
    addFieldsToEntity(entity, newEntity);
    addTextureEntityToMap(layer, newEntity);
}

ColliderType Tilemap::getColliderType(const std::string& entityName) {
    if (entityName == "Door") {
        return ColliderType::door;
    }

    else  if (entityName == "Save") {
        return ColliderType::save;
    }

    else if (entityName == "Chest") {
        return ColliderType::chest;

    } else if (entityName == "Heart") {
        return ColliderType::heart;

    } else if (entityName == "Jump") {
        return ColliderType::shoes;
    }

    else if (entityName == "Key") {
        return ColliderType::item;
    }

    return ColliderType::none;
}

void Tilemap::addFieldsToEntity(const ldtk::Entity& entity, TextureEntity& textureEntity) {
    auto &fields = textureEntity.fields;
    if (textureEntity.colliderType == ColliderType::door) {
        if (hasField(entity, "Link")) {
            auto linkField = entity.getField<ldtk::FieldType::EntityRef>("Link");
            fields.insert(std::pair("Link", linkField.value().level_iid.str()));
            fields.insert(std::pair("Position_x", std::to_string(linkField.value()->getPosition().x)));
            fields.insert(std::pair("Position_y", std::to_string(linkField.value()->getPosition().y)));
        }

        if (hasField(entity, "open")) {
            auto openField = entity.getField<bool>("open");
            fields.insert(std::pair("open", std::to_string(openField.value())));
        }
    }

    else if (textureEntity.colliderType == ColliderType::item) {
        if (hasField(entity, "Door")) {
            auto linkField = entity.getField<ldtk::FieldType::EntityRef>("Door");
            fields.insert(std::pair("Door", linkField.value()->iid.str())); // get door iidy
        }
    }
}

void Tilemap::addFieldsToEntity(const ldtk::Entity& entity, ShapeEntity& textureEntity) {
    auto &fields = textureEntity.fields;
    if (entity.getName() == "Player") {
        //auto linkField = entity.getField<ldtk::FieldType::EntityRef>("Health");
        //fields.insert(std::pair("Health", linkField.value().level_iid.str()));
    }

    else if (entity.getName() == "Enemy") {
        auto health = entity.getField<int>("Health");
        auto name = entity.getField<std::string>("Name");
        fields.insert(std::pair("Health", std::to_string(health.value())));
        fields.insert(std::pair("Name", name.value()));
    }
}

void Tilemap::addTextureEntityToMap(const std::string& layer, TextureEntity& textureEntity){
    if (auto search = textureEntities.find(layer); search != textureEntities.end()) {
        // there exist a TextureEntity element for the layer
        auto &e = textureEntities.at(layer);
        e.push_back(textureEntity);

    } else {
        // no TextureEntity elment for the layer exist
        textureEntities.insert(std::pair{layer, std::vector<TextureEntity>{textureEntity}});
    }
}

void Tilemap::addShapeEntity(const std::string& layer, const ldtk::Entity& entity)
{
    sf::Vector2f position{
        (float)entity.getPosition().x + entity.getPivot().x,
        (float)entity.getPosition().y + entity.getPivot().y
    };
    sf::Vector2f size{
        (float )entity.getTextureRect().width,
        (float )entity.getTextureRect().height
    };

    ShapeEntity newEntity{
        entity.getName(),
        entity.iid.str(),
        position,
        size
    };
    addFieldsToEntity(entity, newEntity);
    addShapeEntityToMap(layer, newEntity);
}

void Tilemap::addShapeEntityToMap(const std::string& layer, ShapeEntity& shapeEntity) {
    if (auto search = shapeEntities.find(layer); search != shapeEntities.end()) {
        // there exist a ShapeEntity element for the layer
        auto &e = shapeEntities.at(layer);
        e.push_back(shapeEntity);

    } else {
        // no ShapeEntity elment for the layer exist
        shapeEntities.insert(std::pair{layer, std::vector<ShapeEntity>{shapeEntity}});
    }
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
        return ColliderType::ground;
    case 2:
        return ColliderType::ground;
    case 3:
        return ColliderType::ladder;
    default:
        return ColliderType::none;
    }
}


std::vector<ShapeEntity> Tilemap::getShapeEntities(const std::string& layer)
{
    return shapeEntities.at(layer);
}
std::vector<ShapeEntity> Tilemap::getShapeEntities(const std::string& layer, const std::string& name)
{
    auto entities = shapeEntities.at(layer);
    std::vector<ShapeEntity> filteredVector{};
    std::copy_if(entities.begin(), entities.end(), std::back_inserter(filteredVector), [name](const ShapeEntity& entity) {
        return entity.name == name;
    });
    return filteredVector;
}

std::vector<TextureEntity> Tilemap::getTextureEntities(const std::string& layer)
{
    return textureEntities.at(layer);
}
std::vector<TextureEntity> Tilemap::getTextureEntities(const std::string& layer, const std::string& name)
{
    auto entities = textureEntities.at(layer);
    std::vector<TextureEntity> filteredVector;
    std::copy_if(entities.begin(), entities.end(), std::back_inserter(filteredVector), [name](const TextureEntity& entity) {
        return entity.name == name;
    });
    return filteredVector;
}

bool Tilemap::hasField(const ldtk::Entity& entity, const std::string& field) {
    auto fields = entity.allFields();
    auto it = find_if(fields.begin(), fields.end(), [field] (const ldtk::FieldDef& f) { return f.name == field;} );
    return it != fields.end();

}
std::string Tilemap::getMusic()
{
    return music;
}

// ++++++++++++++++++++++++
bool TextureEntity::containsField(const std::string& key) {
    auto it = find_if(fields.begin(), fields.end(), [key] (const std::pair<std::string , std::string> & t) { return t.first == key;} );
    return it != fields.end();
}
