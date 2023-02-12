//
// Created by chris on 21.01.2023.
//

#ifndef CPP_METROIDVANIA_ENTITYBUILDER_H
#define CPP_METROIDVANIA_ENTITYBUILDER_H

#include "../Tilemap.h"
#include "../manager/TextureManager.h"
#include "Builder.h"
#include "LDtkLoader/Entity.hpp"
#include <SFML/System/Vector2.hpp>
class EntityBuilder : public Builder {
  public:
    ecs::EntityId build(const TextureEntity& textureEntity, sf::Vector2f scale);
    ecs::EntityId buildChest(const TextureEntity& textureEntity, sf::Vector2f scale);
    ecs::EntityId buildSave(const TextureEntity& textureEntity, sf::Vector2f scale);
    ecs::EntityId buildDoor(TextureEntity textureEntity, sf::Vector2f scale);
    ecs::EntityId buildKey(const TextureEntity& textureEntity, sf::Vector2f scale);
    ecs::EntityId buildHeart(const TextureEntity& textureEntity, sf::Vector2f scale);
    ecs::EntityId buildShoes(const TextureEntity& textureEntity, sf::Vector2f scale);

    EntityBuilder(ecs::ECS &ecs, TextureManager &textureManager);
  private:
    TextureManager &textureManager;
    std::shared_ptr<sf::Sprite> buildSprite(TextureEntity textureEntity,sf::Vector2f scale);
};

#endif // CPP_METROIDVANIA_ENTITYBUILDER_H
