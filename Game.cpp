//
// Created by chris on 30.11.2022.
//

#include "Game.h"
#include "builder/HudBuilder.h"
#include "components/HealthBar.h"
#include "systems/HudSystem.h"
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
    loadLevel(0);
    menu = menuBuilder.build();

    levelSize = _tileMap.getLevelSize() * 2;
    HudBuilder hudBuilder(ecs);
    hudBuilder.build(player);
}

void Game::loadLevel(int level)
{
    // start with level0
    _tileMap.setLevel(level);

    // order of creation is important for rendering...

    auto bgTextures = _tileMap.getTextureTiles().at("Background");
    auto bgTextureTiles = tileBuilder.build(bgTextures, {2,2});
    addTiles(bgTextureTiles);
    std::cout << "Retrieved texture tiles for background" << std::endl;

    /*
    auto collisionsInvisible = _tileMap.getTextureTiles().at("Collisions_invisible");
    auto newCollidersInvisible = tileBuilder.build(collisionsInvisible, {2,2});
    addColliders(newCollidersInvisible);
    std::cout << "Retrieved texture tiles for invisible collisions" << std::endl;
    */

    auto collisions = _tileMap.getTextureTiles().at("Collisions");
    auto newColliders = tileBuilder.build(collisions, {2,2});
    addColliders(newColliders);
    std::cout << "Retrieved texture tiles for collisions" << std::endl;


    auto entities = _tileMap.getTextureTiles().at("Entities");
    std::cout << "Retrieved texture tiles" << std::endl;
    auto newEntities = tileBuilder.build(entities, {2,2});
    addTiles(newEntities);

    // on level 0 no player has been added therefore it will be created
    if (level == 0) {
        createPlayer();
    }

    createEnemies();
    levelSize = _tileMap.getLevelSize() * 2;
}

void Game::createPlayer()
{
    auto iids = _tileMap.getEntityShapeIds("Entities", "Player");
    // there should be just one player
    if (iids.size() == 1) {
        const ldtk::Entity& playerPosShape = _tileMap.getEntityShape("Entities", iids.at(0));
        sf::Vector2f pos = Tilemap::intPointToVector2f(playerPosShape.getPosition());
        pos.x *= 2;
        pos.y *= 2;
        player = playerBuilder.build(pos, {2,2});
    }
}

void Game::createEnemies() {
    auto iids = _tileMap.getEntityShapeIds("Entities", "Enemy");

    for (const auto& iid : iids) {
        const ldtk::Entity& entity = _tileMap.getEntityShape("Entities", iid);
        auto type = entity.getField<std::string>("type");
        auto pos = Tilemap::intPointToVector2f(entity.getPosition());
        pos.x *= 2;
        pos.y *= 2;
        auto name = entity.getField<std::string>("Name");
        std::cout << name.value() << std::endl;

        // TODO load other parameters from tilemap
        //auto  health = entity.getField<int>("Health");
        if (name.value() == "Melee") {
            addEnemy(enemyBuilder.buildMelee(player, pos));
        }

        else if (name.value() == "Ranged") {
            addEnemy(enemyBuilder.buildRanged(player, pos, projectileBuilder));
        }
    }
}