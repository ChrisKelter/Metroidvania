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

struct Drawable : std::shared_ptr<sf::Drawable> {};

struct Collider : std::shared_ptr<sf::Sprite> {
    ColliderType type = ColliderType::ground;
};

enum Action { moveLeft, moveRight, jump, jumpLeft, jumpRight, none, attack, run
};


struct Physics {
    float mass = 0.0;
    sf::Vector2f force{0,0};
    sf::Vector2f movingForce{0,0};
    sf::Time jumpForceDuration = sf::Time::Zero;
    sf::Time jumpCurrentForceDuration = sf::Time::Zero;
};

struct CollisionState {
    bool groundCollision = false;
};


struct Attack{
    float damage = 10;
    float range = 100;
    sf::Time cooldown = sf::seconds(1);
    sf::Time currentCooldown = sf::Time::Zero;
};

struct Health {
    float current = 100;
    float max = 100;
};

struct Patrol {
    float visionRange = 300;
    float speed = 20;
    sf::Time totalTime = sf::Time::Zero;
    sf::Time switchTime = sf::seconds(3);

};

struct Chase {
    float speed = 80;
    float range = 500;
};

enum CurrentState{paused, playing};

struct Pause {
    sf::Time totalTime = sf::Time::Zero;
};

struct Play {
    sf::Time totalTime = sf::Time::Zero;
};

struct MenuGraphical{
    sf::Vector2f menuPosition{200, 170}; 
    sf::Vector2f pausePosition{400, 290};
    sf::Vector2f exitPosition{400, 430}; 
    sf::Vector2f menuSize{600, 400}; 
    sf::Vector2f buttonSize{200, 100}; 

    sf::RectangleShape exitButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape pauseButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape menuBackground = sf::RectangleShape(menuSize);
}; 




struct RespawnPoint : sf::Vector2f {};
