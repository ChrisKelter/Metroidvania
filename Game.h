//
// Created by chris on 30.11.2022.
//

#ifndef CPP_METROIDVANIA_GAME_H
#define CPP_METROIDVANIA_GAME_H

#include "Tilemap.h"
#include "builder/EnemyBuilder.h"
#include "builder/EntityBuilder.h"
#include "builder/MenuBuilder.h"
#include "builder/PlayerBuilder.h"
#include "builder/TileBuilder.h"
#include "manager/MusicManager.h"
#include "manager/TextureManager.h"
#include "builder/MinimapBuilder.h"
#include "builder/WorldmapBuilder.h"
#include "systems/MenuSystem.h"
#include "systems/PersistenceSystem.h"

class Game {
  private:
    ecs::ECS &ecs;
    ecs::EntityId player;
    ecs::EntityId menu;
    ecs::EntityId minimap;
    ecs::EntityId worldmap;
    sf::Vector2i levelSize{};
    std::vector<ecs::EntityId> colliders{};
    Tilemap _tileMap{"resources", "tilemap", "map.ldtk"};
    TextureManager textureManager{"resources"};
    SoundManager soundManager{"resources/sound"};
    MusicManager musicManager{"resources/music"};
    PlayerBuilder playerBuilder{ecs, textureManager, soundManager};
    TileBuilder tileBuilder{ecs, textureManager};
    EnemyBuilder enemyBuilder{ecs, textureManager, soundManager};
    MenuBuilder menuBuilder{ecs, textureManager};
    ProjectileBuilder projectileBuilder{ecs, textureManager};
    EntityBuilder entityBuilder{ecs, textureManager};
    PersistenceSystem &persistenceSystem = ecs.getSystem<PersistenceSystem>();
    MinimapBuilder minimapBuilder{ecs};
    WorldmapBuilder worldmapBuilder{ecs};
    bool initialized = false;
    // func
    void createPlayer();
    void createEnemies();
    void createEntities();

    void addCollider(ecs::EntityId collider);
    void addColliders(const std::vector<ecs::EntityId>& colliders);

    void clearLevel();
    SaveSlot slot = SaveSlot::slot1;

    void loadLevelFromTileMap();

  public:
    explicit Game(ecs::ECS &ecs);
    ecs::EntityId getPlayer() const {return player;};
    ecs::EntityId getMenu() const {return menu;}
    ecs::EntityId getWorldmap() const {return worldmap;}
    sf::Vector2i getLevelSize() {return levelSize; };
    void switchLevel(std::string uuid);
    std::vector<ecs::EntityId> getColliders() {return colliders;};
    void removePersistently(ecs::EntityId entity);
    bool debug = false;
    void save();
    void load();
    void newGame();
};

#endif // CPP_METROIDVANIA_GAME_H
