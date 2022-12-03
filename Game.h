//
// Created by chris on 30.11.2022.
//

#ifndef CPP_METROIDVANIA_GAME_H
#define CPP_METROIDVANIA_GAME_H

#include "TextureManager.h"
#include "Tilemap.h"
#include "builder/EnemyBuilder.h"
#include "builder/PlayerBuilder.h"
#include "builder/TileBuilder.h"
#include "ecs/ECS.h"

class Game {
  private:
    ecs::ECS &_ecs;
    ecs::EntityId _player = -1;
    sf::Vector2i levelSize{};
    std::vector<ecs::EntityId> _tiles{};
    std::vector<ecs::EntityId> _enemies{};
    std::vector<ecs::EntityId> _colliders{};
    Tilemap _tileMap{"../resources", "tilemap", "Typical_2D_platformer_example.ldtk"};
    TextureManager textureManager{"../resources"};
    PlayerBuilder playerBuilder{_ecs, textureManager};
    TileBuilder tileBuilder{_ecs, textureManager};
    EnemyBuilder enemyBuilder{_ecs, textureManager};

  public:
    explicit Game(ecs::ECS &ecs);
    void setPlayer(ecs::EntityId player) {_player = player; };
    ecs::EntityId getPlayer() const {return _player;}
    void addEnemy(ecs::EntityId enemy);
    void clearEnemies();
    void removeEnemy(ecs::EntityId enemy);

    void clearTiles();
    void addTile(ecs::EntityId tile);
    void addTiles(std::vector<ecs::EntityId> tiles);
    std::vector<ecs::EntityId> getTiles() {return _tiles;};
    void clearColliders();
    void addCollider(ecs::EntityId collider);
    void addColliders(std::vector<ecs::EntityId> colliders);
    std::vector<ecs::EntityId> getColliders() {return _colliders;};

    sf::Vector2i getLevelSize() {return levelSize; };

};

#endif // CPP_METROIDVANIA_GAME_H
