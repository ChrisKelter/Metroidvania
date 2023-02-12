//
// Created by chris on 21.01.2023.
//

#include "EntityBuilder.h"
#include "../Tilemap.h"
#include "../components/Item.h"
#include "../components/Persistable.h"
EntityBuilder::EntityBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), textureManager(textureManager) { }

std::shared_ptr<sf::Sprite> EntityBuilder::buildSprite(TextureEntity textureEntity,sf::Vector2f scale) {
    auto tx = textureManager.loadTexture(std::move(textureEntity.texture));
    sf::Vector2f position = {textureEntity.position};


    auto sprite = std::make_shared<sf::Sprite>();
    if (textureEntity.flip.x) {
        scale.x *= -1;
        position.x += textureEntity.size.x;
    }

    if (textureEntity.flip.y) {
        scale.y *= -1;
        position.y += textureEntity.size.y;
    }

    position.x *= fabsf(scale.x);
    position.y *= fabsf(scale.y);
    sprite->setPosition(position);
    sprite->setTexture(*tx);
    sprite->setTextureRect(textureEntity.textureRect);

    sprite->setScale(scale);
    return sprite;
}

ecs::EntityId EntityBuilder::build(const TextureEntity& textureEntity, sf::Vector2f scale = {1,1}) {
    auto sprite = buildSprite(textureEntity, scale);
    auto entity = ecs.createEntity();
    ecs.addComponent(entity, Position{sprite});
    ecs.addComponent(entity, Drawable{sprite});
    ecs.addComponent(entity, Collider{sprite, textureEntity.colliderType});
    return entity;
}

ecs::EntityId EntityBuilder::buildDoor(TextureEntity textureEntity, sf::Vector2f scale = {1,1}) {
    auto entity = build(textureEntity, scale);
    sf::Vector2f linkPosition{
        std::stof(textureEntity.fields.at("Position_x")) * fabsf(scale.x),
        std::stof(textureEntity.fields.at("Position_y")) * fabsf(scale.y)
    };
    Door door {
        textureEntity.fields.at("Link"),
        textureEntity.fields.at("open") == "1",
        linkPosition,
        textureEntity.iid
    };
    ecs.addComponent(entity, std::move(door));
    /*if (textureEntity.containsField("Link")) {
        ecs.addComponent(entity, DoorLink{textureEntity.fields.at("Link")});
    }

    else {
        ecs.addComponent(entity, DoorLink{"NO LINK"});
    }*/

    return entity;
}

ecs::EntityId EntityBuilder::buildKey(const TextureEntity& textureEntity, sf::Vector2f scale) {
    auto entity = build(textureEntity, scale);
    Key key{textureEntity.name, textureEntity.fields.at("Door")}; // get iid of door (the key can open)
    ecs.addComponent(entity, std::move(key));
    ecs.addComponent(entity, Persistable::create<Position, Key>(textureEntity.iid, ecs, entity));
    return entity;
}

ecs::EntityId EntityBuilder::buildSave(const TextureEntity& textureEntity, sf::Vector2f scale = {1,1}) {
    auto entity = build(textureEntity, scale);;
    return entity;
}

ecs::EntityId EntityBuilder::buildChest(const TextureEntity& textureEntity, sf::Vector2f scale) {
    auto entity = build(textureEntity, scale);
    return entity;
}

ecs::EntityId EntityBuilder::buildHeart(const TextureEntity& textureEntity, sf::Vector2f scale) {
    auto entity = build(textureEntity, scale);
    Heart heart{textureEntity.name};
    ecs.addComponent(entity, std::move(heart));
    ecs.addComponent(entity, Persistable::create<Position, Heart>(textureEntity.iid, ecs, entity));
    return entity;
}

ecs::EntityId EntityBuilder::buildShoes(const TextureEntity& textureEntity, sf::Vector2f scale) {
    auto entity = build(textureEntity, scale);
    JumpItem jumpItem{textureEntity.name};
    ecs.addComponent(entity, std::move(jumpItem));
    ecs.addComponent(entity, Persistable::create<Position, JumpItem>(textureEntity.iid, ecs, entity));
    return entity;
}
