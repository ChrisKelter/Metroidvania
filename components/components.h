//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include "../ecs/ECS.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <functional>
#include <iostream>
#include <memory>
#include <utility>

enum class ColliderType { player, ground, ladder, projectile, none };

struct Position : std::shared_ptr<sf::Transformable> {};

struct Velocity : public sf::Vector2f {};

struct Drawable : std::shared_ptr<sf::Drawable> {};

struct Collider : std::shared_ptr<sf::Sprite> {
    ColliderType type = ColliderType::ground;
};

enum class Action { moveLeft, moveRight, jump, jumpLeft, jumpRight, none, attack, run };

struct Physics {
    float mass = 0.0;
    sf::Vector2f force{0, 0};
    sf::Vector2f movingForce{0, 0};
    sf::Time jumpForceDuration = sf::Time::Zero;
    sf::Time jumpCurrentForceDuration = sf::Time::Zero;
};

struct CollisionState {
    bool groundCollision = false;
};

struct MeleeAttack {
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
    float visionRange;
    float speed;
    sf::Time switchTime;
    sf::Time totalTime = sf::Time::Zero;
};

struct Chase {
    float speed;
    float range;
};

struct Flee {
    float speed;
    float range;
};

struct RangedAttack {
    float speed;
    float damage;
    float range;
    sf::Time cooldown = sf::seconds(1);
    sf::Time currentCooldown = sf::Time::Zero;
};

struct FiredProjectile {
    ecs::EntityId shooter;
    float damage;
};

struct BulletGenerator {
    std::function<ecs::EntityId(const sf::Vector2f startPosition, const sf::Vector2f targetPosition,
                                const RangedAttack attack)>
        generate;
};

enum CurrentState{paused, playing, mainMenu, gameWon, playerDead, statsMenu, inventoryMenu};


struct MenuGraphical{
    sf::View view = sf::View(sf::Vector2f(500, 300), sf::Vector2f(1000, 600)); // TODO fix hardcoded view

    sf::Vector2f menuPosition{320, 40}; 
    //sf::Vector2f menuSize{600, 500}; 
    sf::Vector2f menuSize{350, 500}; 
    sf::Vector2f continuePosition{370, 140};
    sf::Vector2f goMainPosition{370, 240};
    sf::Vector2f inventoryPosition{370, 340};
    sf::Vector2f statsPosition{370, 440};

    sf::Vector2f mainMenuSize{1000, 600}; 
    sf::Vector2f mainMenuPosition{0, 0}; 
    sf::Vector2f gameTitlePosition{300, 10}; 
    sf::Vector2f loadGamePosition{300, 150}; 
    sf::Vector2f newGamePosition{300, 290}; 
    sf::Vector2f exitPosition{300, 430}; 
    
    sf::Vector2f mainMenuButtonSize{350, 100};
    sf::Vector2f buttonSize{250, 70}; 
    sf::Vector2f smallButtonSize{70, 70}; 
    sf::Vector2f gameTitleSize{350, 100}; 

    sf::Vector2f backButtonPosition{340, 450}; 

    sf::Vector2f gameOverTextPosition{350, 150}; 

    sf::RectangleShape exitButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape loadGameButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape newGameButton = sf::RectangleShape(buttonSize);

    sf::RectangleShape continueButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape goMainButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape inventoryButton = sf::RectangleShape(buttonSize);
    sf::RectangleShape statsButton = sf::RectangleShape(buttonSize);

    sf::RectangleShape backButton = sf::RectangleShape(buttonSize);

}; 




struct RespawnPoint : sf::Vector2f {};
const RespawnPoint noRespawn = {sf::Vector2f{INFINITY, INFINITY}};
