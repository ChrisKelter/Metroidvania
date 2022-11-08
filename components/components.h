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

struct AnimatedSprite {
    sf::Texture *texture = new sf::Texture();
    sf::Time totalTime = sf::Time::Zero;
    int frame = 0;

    std::shared_ptr<sf::Shape> sprite;
    int width;
    int height;
    int frames;
    sf::Time switchTime = sf::seconds(1.0 / 8);

    AnimatedSprite(const std::string &texturePath, int frames, sf::Time &&switchTime)
        : frames(frames), switchTime(switchTime)
    {
        (*texture).loadFromFile(texturePath);
        width = (int)(*texture).getSize().x / frames;
        height = (int)(*texture).getSize().y;
        sprite = std::make_shared<sf::RectangleShape>(sf::Vector2f{static_cast<float>(width), static_cast<float>(height)});
        //sprite->setTextureRect(sf::IntRect(0, 0, width, height));
        sprite->setTexture(texture);
    }

    // move constructor
    AnimatedSprite(AnimatedSprite &&other) noexcept
        : texture(other.texture), totalTime(other.totalTime), frame(other.frame),
          sprite(std::move(other.sprite)), width(other.width), height(other.height), frames(other.frames),
          switchTime(other.switchTime)
    {
        sprite->setTexture(texture);
    }
};
