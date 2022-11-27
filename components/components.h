//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <memory>
#include <iostream>
#include <utility>

enum ColliderType {
    player, wall, ceiling, ground
};

struct Position : std::shared_ptr<sf::Transformable> {};

struct Velocity : public sf::Vector2f {};

struct Gravity : public sf::Vector2f {};

struct Drawable : std::shared_ptr<sf::Drawable> {};

struct Collider : std::shared_ptr<sf::Shape> {
    ColliderType type = ColliderType::ground;
};

enum Action {
    moveLeft, moveRight, jump, none
};

struct Physics {
    float mass = 0.0;
    sf::Vector2f force{0,0};
    sf::Vector2f movingForce{0,0};
    sf::Vector2f acceleration{0,0};
};

struct CollisionState {
    sf::Time lastGroundCollision{};
    bool groundCollision = false;
};
/*
struct AnimatedSprite {
    std::shared_ptr<sf::Texture> texture;
    sf::Time totalTime = sf::Time::Zero;
    int frame = 0;

    std::shared_ptr<sf::Shape> sprite;
    sf::Vector2i shapeSize{};
    sf::Vector2i textureOffset;
    int spaceBetween;
    int width;
    int height;
    int frames;
    sf::Time switchTime = sf::seconds(1.0 / 8);

    AnimatedSprite(std::shared_ptr<sf::Texture> _texture, int frames, sf::Time &&switchTime, sf::Vector2i size, sf::Vector2i textureOffset = {})
        : texture(std::move(_texture)), textureOffset(textureOffset), frames(frames), switchTime(switchTime)
    {
        shapeSize = size;
        width = (int)(*texture).getSize().x / frames;
        height = (int)(*texture).getSize().y;
        spaceBetween = ((int)(*texture).getSize().x - shapeSize.x * frames) / frames;   // space between steps
        std::cout << width << " " << height << "  " << spaceBetween << std::endl;
        sprite = std::make_shared<sf::RectangleShape>(sf::Vector2f{shapeSize});
        sprite->setTextureRect(sf::IntRect(textureOffset.x, height - shapeSize.y + textureOffset.y, shapeSize.x, shapeSize.y));
        sprite->setTexture(texture.get());
    }

    // move constructor
    AnimatedSprite(AnimatedSprite &&other) noexcept
        : texture(other.texture), totalTime(other.totalTime), frame(other.frame), sprite(std::move(other.sprite)),
          shapeSize(other.shapeSize), textureOffset(other.textureOffset), spaceBetween(other.spaceBetween), width(other.width),
          height(other.height), frames(other.frames), switchTime(other.switchTime)
    {
        sprite->setTexture(texture.get());
    }
};
*/