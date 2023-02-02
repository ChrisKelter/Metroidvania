//
// Created by chris on 30.11.2022.
//

#ifndef CPP_METROIDVANIA_GAME_H
#define CPP_METROIDVANIA_GAME_H

#include "TextureManager.h"
#include "Tilemap.h"
#include "builder/EnemyBuilder.h"
#include "builder/EntityBuilder.h"
#include "builder/MenuBuilder.h"
#include "builder/PlayerBuilder.h"
#include "builder/TileBuilder.h"
#include "components/MenuWindow.h"
#include "ecs/ECS.h"
#include "systems/MenuSystem.h"
#include "systems/PersistenceSystem.h"

class Game {
  private:
    ecs::ECS &ecs;
    ecs::EntityId player;
    ecs::EntityId menu;
    sf::Vector2i levelSize{};
    std::vector<ecs::EntityId> tiles{};
    std::vector<ecs::EntityId> enemies{};
    std::vector<ecs::EntityId> colliders{};
    std::vector<ecs::EntityId> entities{};
    Tilemap _tileMap{"../resources", "tilemap", "map.ldtk"};
    TextureManager textureManager{"../resources"};
    PlayerBuilder playerBuilder{ecs, textureManager};
    TileBuilder tileBuilder{ecs, textureManager};
    EnemyBuilder enemyBuilder{ecs, textureManager};
    MenuBuilder menuBuilder{ecs, textureManager};
    ProjectileBuilder projectileBuilder{ecs, textureManager};
    EntityBuilder entityBuilder{ecs, textureManager};
    PersistenceSystem &persistenceSystem = ecs.getSystem<PersistenceSystem>();
    bool initialized = false;
    // func
    void createPlayer();
    void createEnemies();
    void createEntities();
    void clearLevel();
    SaveSlot slot = SaveSlot::slot1;

  public:
    explicit Game(ecs::ECS &ecs);
    void setPlayer(ecs::EntityId newPlayer) {player = newPlayer; };
    ecs::EntityId getPlayer() const {return player;}
    void setMenu(ecs::EntityId newMenu) {menu = newMenu; };
    ecs::EntityId getMenu() const {return menu;}
    void addEnemy(ecs::EntityId enemy);
    void clearEnemies();
    void removeEnemy(ecs::EntityId enemy);

    void addEntity(ecs::EntityId entity);
    void clearEntities();
    void removeEntity(ecs::EntityId entity);
    std::vector<ecs::EntityId> getEntities();

    void clearTiles();
    void addTile(ecs::EntityId tile);
    void addTiles(std::vector<ecs::EntityId> tiles);
    std::vector<ecs::EntityId> getTiles() {return tiles;};
    void clearColliders();
    void addCollider(ecs::EntityId collider);
    void addColliders(const std::vector<ecs::EntityId>& colliders);
    std::vector<ecs::EntityId> getColliders() {return colliders;};
    void loadLevelFromTileMap();

    sf::Vector2i getLevelSize() {return levelSize; };
    void initializeGame();
    void switchLevel(std::string uuid);
    ShapeEntity getPlayerShapeEntity();

    bool debug = false;
    void save();
    void load();
};

#endif // CPP_METROIDVANIA_GAME_H
