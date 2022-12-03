//
// Created by chris on 30.11.2022.
//

#include "Game.h"
void Game::addEnemy(ecs::EntityId enemy) {
    _enemies.push_back(enemy);
}
void Game::clearEnemies() {
    for (auto enemy : _enemies) {
        _ecs.deleteEntity(enemy);
    }
    _enemies.clear();
}
void Game::removeEnemy(ecs::EntityId enemy) {
    _ecs.deleteEntity(enemy);
    _enemies.erase(std::remove(_enemies.begin(), _enemies.end(), enemy), _enemies.end());
}
void Game::clearTiles() {
    for (auto tile : _tiles) {
        _ecs.deleteEntity(tile);
    }
    _tiles.clear();
}
void Game::addTile(ecs::EntityId tile) {
    _tiles.push_back(tile);
}
void Game::addTiles(std::vector<ecs::EntityId> tiles) {
    _tiles.insert(_tiles.end(), tiles.begin(), tiles.end());
}
void Game::clearColliders() {
    for (auto collider : _colliders) {
        _ecs.deleteEntity(collider);
    }
    _colliders.clear();
}
void Game::addCollider(ecs::EntityId collider) {
    _colliders.push_back(collider);
}
void Game::addColliders(std::vector<ecs::EntityId> colliders) {
    _colliders.insert(_colliders.end(), colliders.begin(), colliders.end());
}
Game::Game(ecs::ECS &ecs) : _ecs(ecs) {
    // start with level0
    _tileMap.setLevel(0);

    // order of creation is important for rendering...
    auto wallShadows = _tileMap.getTextureTiles().at("Wall_shadows");
    auto shadowTiles = tileBuilder.build(wallShadows, {2,2});
    addTiles(shadowTiles);

    auto bgTextures = _tileMap.getTextureTiles().at("Bg_textures");
    auto bgTextureTiles = tileBuilder.build(bgTextures, {2,2});
    addTiles(bgTextureTiles);

    auto collisions = _tileMap.getTextureTiles().at("Collisions");
    auto colliders = tileBuilder.build(collisions, {2,2});
    addColliders(colliders);

    _player = playerBuilder.build(sf::Vector2f{400,330}, {2,2});
    enemyBuilder.build(_player, sf::Vector2f(430, 490));
    enemyBuilder.build(_player, sf::Vector2f(900, 200));

    levelSize = _tileMap.getLevelSize() * 2;
}
