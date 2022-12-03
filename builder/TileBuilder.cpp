//
// Created by chris on 29.11.2022.
//

#include "TileBuilder.h"

#include <cmath>
#include <utility>
TileBuilder::TileBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), _textureManager(textureManager)  { }


ecs::EntityId TileBuilder::build(sf::Vector2f position, sf::Vector2f size, sf::Vector2f scale = {1,1})
{
    auto groundTile = std::make_shared<sf::Sprite>();
    groundTile->setPosition(position);
    groundTile->setScale(scale);
    groundTile->setTextureRect(sf::IntRect{0,0, static_cast<int>(size.x), static_cast<int>(size.y)});

    auto entity = _ecs.createEntity();
    _ecs.addComponent(entity, Position{groundTile});
    _ecs.addComponent(entity, std::forward<Drawable>(Drawable{groundTile}));
    _ecs.addComponent(entity, std::forward<Collider>(Collider{groundTile, ColliderType::ground}));
    _ecs.addComponent(entity, std::forward<Velocity>(Velocity{sf::Vector2f {0,0}}));
    _ecs.addComponent(entity, CollisionState{});

    return entity;
}
ecs::EntityId TileBuilder::build(sf::Vector2f position, sf::Vector2f size, std::string texture, sf::IntRect textureRect, sf::Vector2<bool> flip = {false, false}, sf::Vector2f scale = {1,1})
{

    auto tx = _textureManager.loadTexture(std::move(texture));

    auto groundTile = std::make_shared<sf::Sprite>();
    if (flip.x) {
        scale.x *= -1;
        position.x += size.x;
    }

    if (flip.y) {
        scale.y *= -1;
        position.y += size.y;
    }

    position.x *= fabs(scale.x);
    position.y *= fabs(scale.y);
    groundTile->setPosition(position);
    groundTile->setTexture(*tx);
    groundTile->setTextureRect(textureRect);

    groundTile->setScale(scale);

    auto entity = _ecs.createEntity();
    _ecs.addComponent(entity, Position{groundTile});
    _ecs.addComponent(entity, std::forward<Drawable>(Drawable{groundTile}));
    _ecs.addComponent(entity, std::forward<Collider>(Collider{groundTile, ColliderType::ground}));
    _ecs.addComponent(entity, std::forward<Velocity>(Velocity{sf::Vector2f {0,0}}));
    _ecs.addComponent(entity, CollisionState{});
    std::cout << groundTile->getPosition().x << " : " << groundTile->getPosition().y << std::endl;

    return entity;
}

ecs::EntityId TileBuilder::build(const TextureTile& tile, sf::Vector2f scale = sf::Vector2f{1,1})
{
    return build(tile.position, tile.size, tile.texture, tile.textureRect, tile.flip, scale);
}

std::vector<ecs::EntityId> TileBuilder::build(const std::vector<TextureTile>& tiles, sf::Vector2f scale) {
    std::vector<ecs::EntityId> tileIds{};
    for (const auto& tile : tiles) {
        ;
        tileIds.push_back(build(tile.position, tile.size, tile.texture, tile.textureRect, tile.flip, scale));
    }
    return tileIds;
}
