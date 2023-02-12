//
// Created by chris on 29.11.2022.
//

#ifndef CPP_METROIDVANIA_TILEBUILDER_H
#define CPP_METROIDVANIA_TILEBUILDER_H

#include "../Tilemap.h"
#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../manager/TextureManager.h"
#include "Builder.h"

class TileBuilder : public Builder {
   public:
    TileBuilder(ecs::ECS &ecs, TextureManager &textureManager);
    ecs::EntityId build(sf::Vector2f position, sf::Vector2f size, sf::Vector2f scale);
    ecs::EntityId build(sf::Vector2f position, sf::Vector2f size, std::string texture, sf::IntRect textureRect, sf::Vector2<bool> flip, sf::Vector2f scale, ColliderType colliderType);
    ecs::EntityId build(const TextureTile& tile, sf::Vector2f scale);
    ecs::EntityId buildColliderOnly(const TextureTile & tile, sf::Vector2f scale = {1,1});
    std::vector<ecs::EntityId> build(const std::vector<TextureTile>& tiles, sf::Vector2f scale);
    std::vector<ecs::EntityId> buildColliderOnly(const std::vector<TextureTile>& tiles, sf::Vector2f scale = {1,1});
  private:
    TextureManager &_textureManager;
};

#endif // CPP_METROIDVANIA_TILEBUILDER_H
