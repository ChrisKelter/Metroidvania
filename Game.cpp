//
// Created by chris on 30.11.2022.
//

#include "Game.h"

#include <utility>
#include "builder/HudBuilder.h"
#include "components/HealthBar.h"
#include "components/Item.h"
#include "systems/HudSystem.h"
#include <utility>

void Game::removePersistently(const ecs::EntityId entity) {
    // save entity to be deleted and not restored on load again
    if (ecs.hasComponent<Persistable>(entity)) {
        const auto iid = ecs.getComponent<Persistable>(entity).iid;
        persistenceSystem.saveEntity(ecs, entity);
        persistenceSystem.addSkippedInstance(SaveSlot::temp, iid);
    }
    ecs.deleteEntity(entity);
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
    // start with last saved level, 0 if no save exists
    const auto savedLevel = persistenceSystem.getLevel(slot);
    int level = savedLevel.value_or(0);

    _tileMap.setLevel(level);
    loadLevelFromTileMap();
    if (savedLevel.has_value()) {
        persistenceSystem.load(Game::ecs, slot);
    } else {
        persistenceSystem.setLevel(0, slot);
        persistenceSystem.save(Game::ecs, slot);
    }

    levelSize = _tileMap.getLevelSize() * 2;
    HudBuilder hudBuilder(ecs);
    hudBuilder.build(player);
    menu = menuBuilder.build(player);
}

void Game::switchLevel(std::string iid)
{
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
    tileBuilder.build(bgTextures, {2,2});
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
        worldmap = worldmapBuilder.build(player);
    }

    // creates the enemies of a level
    createEnemies();
    levelSize = _tileMap.getLevelSize() * 2;    // factor is scale factor

    HudBuilder hudBuilder(ecs);
    hudBuilder.build(player);

    std::vector<TextureEntity> entities = _tileMap.getTextureEntities("Entities");

    minimapBuilder.build(player, collisions, entities);

    if (!(worldmapBuilder.hasSubmap(worldmap, _tileMap.getLevel()))) {
        int level = _tileMap.getLevel();
        std::cout << "Adding submap" << std::endl;
        std::cout <<  level << std::endl;
        worldmapBuilder.addSubmap(worldmap, entities, collisions, _tileMap.getLevel());
    }

    musicManager.startMusic(_tileMap.getMusic());
}

void Game::clearLevel()
{
    ecs.clearExcept({player, menu, worldmap});
    colliders.clear();
}


void Game::createPlayer()
{
    // there should be just one player
    auto playerShapes = _tileMap.getShapeEntities("Entities", "Player");
    assert(playerShapes.size() == 1);
    auto playerShape = playerShapes.at(0);
    player = playerBuilder.build(playerShape.position, {2,2});
}

void Game::createEnemies() {
    const auto &toSkip = persistenceSystem.getSkippedInstances(SaveSlot::temp);

    auto enemyShapes = _tileMap.getShapeEntities("Entities", "Enemy");
    for (const auto& enemy : enemyShapes) {
        if (toSkip.contains(enemy.instanceId)) {
            continue;
        }

        // TODO load other parameters from tilemap
        auto fields = enemy.fields;
        auto name = fields.at("Name");

        if (name == "Melee") {
            enemyBuilder.buildMelee(player, enemy.instanceId, enemy.position, {2, 2});
        }
        else if (name == "Ranged") {
            enemyBuilder.buildRanged(player, enemy.instanceId, enemy.position, projectileBuilder, {2, 2});
        }
        else if (name == "Boss") {
            enemyBuilder.buildBoss(player, enemy.instanceId, enemy.position, projectileBuilder, {4, 4});
        } else {
            std::cerr << "Unknown enemy type: " << name << std::endl;
        }

    }

}

void Game::createEntities() {
    const auto &toSkip = persistenceSystem.getSkippedInstances(SaveSlot::temp);

    for (const auto &textureEntity : _tileMap.getTextureEntities("Entities")) {
        if (toSkip.contains(textureEntity.iid)) {
            continue;
        }
        if (textureEntity.name == "Door") {
            entityBuilder.buildDoor(textureEntity, {2,2});
        }
        else if (textureEntity.name == "Save") {
            entityBuilder.buildSave(textureEntity, {2,2});
        }
        else if (textureEntity.name == "Chest") {
            entityBuilder.buildChest(textureEntity, {2,2});
        }
        else if (textureEntity.name == "Key") {
            entityBuilder.buildKey(textureEntity, {2,2});
        }
        else if (textureEntity.name == "Heart") {
            entityBuilder.buildHeart(textureEntity, {2,2});
        }
        else if (textureEntity.name == "Jump") {
            entityBuilder.buildShoes(textureEntity, {2,2});
        }
    }
}

void Game::save() {
    const auto respawnPoint = ecs.getComponent<Position>(player)->getPosition();
    ecs.getComponent<RespawnPoint>(player) = {respawnPoint};
    persistenceSystem.save(ecs, slot);
    persistenceSystem.setLevel(_tileMap.getLevel(), slot);
}

void Game::load() {
    persistenceSystem.clear(SaveSlot::temp);
    int savedLevel = persistenceSystem.getLevel(slot).value_or(0);

    clearLevel();

    _tileMap.setLevel(savedLevel);
    loadLevelFromTileMap();

    persistenceSystem.load(ecs, slot);
}

void Game::newGame() {
    // as the slot system is not integrated into the menu, we only use slot 1
    persistenceSystem.clear(slot);
    ecs.clearExcept({menu});
    colliders.clear();
    initialized = false;

    int level = 0;
    _tileMap.setLevel(level);
    loadLevelFromTileMap();
    persistenceSystem.setLevel(level, slot);
    persistenceSystem.save(Game::ecs, slot);

    levelSize = _tileMap.getLevelSize() * 2;
    HudBuilder hudBuilder(ecs);
    hudBuilder.build(player);
}
