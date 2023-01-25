//
// Created by chris on 30.11.2022.
//

#include "Game.h"

#include "builder/HudBuilder.h"
#include "components/HealthBar.h"
#include "systems/HudSystem.h"
#include "systems/PersistenceSystem.h"
#include <utility>
void Game::addEnemy(ecs::EntityId enemy) {
    enemies.push_back(enemy);
}
void Game::clearEnemies() {
    for (auto enemy : enemies) {
        ecs.deleteEntity(enemy);
    }
    enemies.clear();
}
void Game::removeEnemy(ecs::EntityId enemy) {
    ecs.deleteEntity(enemy);
    enemies.erase(std::remove(enemies.begin(), enemies.end(), enemy), enemies.end());
}
void Game::clearTiles() {
    for (auto tile : tiles) {
        ecs.deleteEntity(tile);
    }
    tiles.clear();
}
void Game::addTile(ecs::EntityId tile) {
    tiles.push_back(tile);
}
void Game::addTiles(std::vector<ecs::EntityId> newTiles) {
    tiles.insert(this->tiles.end(), newTiles.begin(), newTiles.end());
}
void Game::clearColliders() {
    for (auto collider : colliders) {
        ecs.deleteEntity(collider);
    }
    colliders.clear();
}
void Game::addCollider(ecs::EntityId collider) {
    if(ecs.hasComponent<Collider>(collider)) {
        colliders.push_back(collider);
    }
}
void Game::addColliders(const std::vector<ecs::EntityId>& newColliders) {
    for (auto collider : newColliders) {
        addCollider(collider);
    }
}
Game::Game(ecs::ECS &ecs) : ecs(ecs) {
    initializeGame();
    menu = menuBuilder.build();

    levelSize = _tileMap.getLevelSize() * 2;
    HudBuilder hudBuilder(ecs);
    hudBuilder.build(player);
}

void Game::initializeGame()
{
    // start with level0
    //_tileMap.setLevel("dbaa6250-7820-11ed-8b71-c94c576455be");
    auto &persistenceSystem = ecs.getSystem<PersistenceSystem>();
    int level = persistenceSystem.getLevel(SaveSlot::slot1);
    _tileMap.setLevel(level);
    loadLevelFromTileMap();
    persistenceSystem.load(ecs, SaveSlot::slot1);
}

void Game::switchLevel(std::string iid)
{
    auto &persistenceSystem = ecs.getSystem<PersistenceSystem>();

    persistenceSystem.save(ecs, SaveSlot::temp);
    clearLevel();

    _tileMap.setLevel(std::move(iid));
    loadLevelFromTileMap();

    persistenceSystem.load(ecs, SaveSlot::temp);
}

void Game::loadLevelFromTileMap()
{
    // order of creation is important for rendering...
    auto bgTextures = _tileMap.getTextureTiles().at("Background");
    auto bgTextureTiles = tileBuilder.build(bgTextures, {2,2});
    addTiles(bgTextureTiles);
    std::cout << "Retrieved texture tiles for background" << std::endl;


    auto collisionsInvisible = _tileMap.getTextureTiles().at("Collisions_invisible");
    auto newCollidersInvisible = tileBuilder.buildColliderOnly(collisionsInvisible, {2,2});
    addColliders(newCollidersInvisible);
    std::cout << "Retrieved texture tiles for invisible collisions" << std::endl;


    auto collisions = _tileMap.getTextureTiles().at("Collisions");
    auto newColliders = tileBuilder.build(collisions, {2,2});
    addColliders(newColliders);
    std::cout << "Retrieved texture tiles for collisions" << std::endl;

    // Creates all entities for the level
    createEntities();

    // on level 0 no player has been added therefore it will be created
    if (!initialized) {
        createPlayer();
        initialized = true;
    }

    // creates the enemies of a level
    createEnemies();
    levelSize = _tileMap.getLevelSize() * 2;    // factor is scale factor
}

void Game::clearLevel()
{
    clearTiles();
    clearColliders();
    clearEntities();
    clearEnemies();
}


void Game::createPlayer()
{
    // there should be just one player
    auto playerShapes = _tileMap.getShapeEntities("Entities", "Player");
    if (playerShapes.size() == 1) {
        auto playerShape = playerShapes.at(0);
        player = playerBuilder.build(playerShape.position, {2,2});
    }
}

void Game::createEnemies() {
    auto enemyShapes = _tileMap.getShapeEntities("Entities", "Enemy");
    for (const auto& enemy : enemyShapes) {
        // TODO load other parameters from tilemap
        auto fields = enemy.fields;
        auto name = fields.at("Name");

        if (name == "Melee") {
            addEnemy(enemyBuilder.buildMelee(player, enemy.instanceId, enemy.position, {2, 2}));
        }

        else if (name == "Ranged") {
            addEnemy(enemyBuilder.buildRanged(player, enemy.instanceId, enemy.position, projectileBuilder, {2, 2}));
        }
    }

}

void Game::createEntities() {
    for (const auto& textureEntity : _tileMap.getTextureEntities("Entities")) {
        if (textureEntity.name == "Door") {
            auto entityId = entityBuilder.buildDoor(textureEntity, {2,2});
            addEntity(entityId);
        }
        else if (textureEntity.name == "Save") {
            auto entityId = entityBuilder.buildSave(textureEntity, {2,2});
            addEntity(entityId);
        }
        else if (textureEntity.name == "Chest") {
            auto entityId = entityBuilder.buildChest(textureEntity, {2,2});
            addEntity(entityId);
        }
    }
}
void Game::addEntity(ecs::EntityId entity) {
    entities.push_back(entity);
}

void Game::clearEntities()
{
    for (auto e : entities) {
        ecs.deleteEntity(e);
    }
    entities.clear();
}

void Game::removeEntity(ecs::EntityId entity) {
    ecs.deleteEntity(entity);
    entities.erase(std::remove(entities.begin(), entities.end(), entity), entities.end());
}

std::vector<ecs::EntityId> Game::getEntities() {
    return entities;
}

ShapeEntity Game::getPlayerShapeEntity() {
    // there should be just one player
    auto playerShapes = _tileMap.getShapeEntities("Entities", "Player");
    return playerShapes.at(0);
}

void Game::save() {
    auto &persistenceSystem = ecs.getSystem<PersistenceSystem>();
    persistenceSystem.save(ecs, SaveSlot::slot1);
    persistenceSystem.setLevel(_tileMap.getLevel());
}

void Game::load() {
    auto &persistenceSystem = ecs.getSystem<PersistenceSystem>();
    int savedLevel = persistenceSystem.getLevel(SaveSlot::slot1);

    clearLevel();

    _tileMap.setLevel(savedLevel);
    loadLevelFromTileMap();

    persistenceSystem.load(ecs, SaveSlot::slot1);
}
