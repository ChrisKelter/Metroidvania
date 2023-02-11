//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include "../SerializationUtil.h"
#include "../SoundManager.h"
#include "../ecs/ECS.h"
#include "../serializable.h"
#include <SFML/Audio.hpp>
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <functional>
#include <iostream>
#include <memory>
#include <toml.hpp>
#include <utility>

enum class ColliderType { player, ground, ladder, projectile, door, save, chest, none };

struct Position : std::shared_ptr<sf::Transformable> {};

template <>
struct serializable<Position> {
    static std::string key() { return "position"; }
    static void apply(Position &p, const toml::value &value)
    {
        p->setPosition(SerializationUtil::asFloat(value.at("x")), SerializationUtil::asFloat(value.at("y")));
    }
    static toml::value create(const Position &p)
    {
        return toml::table{{"x", p->getPosition().x}, {"y", p->getPosition().y}};
    }
};

struct CameraPosition : std::shared_ptr<sf::Transformable> {};

template <>
struct serializable<CameraPosition> {
    static std::string key() { return "cameraPosition"; }
    static void apply(CameraPosition &p, const toml::value &value)
    {
        p->setPosition(SerializationUtil::asFloat(value.at("x")), SerializationUtil::asFloat(value.at("y")));
    }
    static toml::value create(const CameraPosition &p)
    {
        return toml::table{{"x", p->getPosition().x}, {"y", p->getPosition().y}};
    }
};

struct Velocity : public sf::Vector2f {};

struct Drawable : std::shared_ptr<sf::Drawable> {};

struct Collider : std::shared_ptr<sf::Sprite> {
    ColliderType type = ColliderType::ground;
};

enum class Action { moveLeft, moveRight, jump, doubleJump, attack, run, interact };

struct Physics {
    float mass = 0.0;
    sf::Vector2f force{0, 0};
    sf::Vector2f movingForce{0, 0};
    sf::Time jumpForceDuration = sf::Time::Zero;
    sf::Time jumpCurrentForceDuration = sf::Time::Zero;
    sf::Time doubleJumpDuration = sf::milliseconds(500);
    sf::Time currentDoubleJumpTimer = sf::Time::Zero;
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

template <>
struct serializable<Health> {
    static std::string key() { return "health"; }
    static void apply(Health &h, const toml::value &value)
    {
        h.current = SerializationUtil::asFloat(value.at("current"));
    }

    static toml::value create(const Health &h) { return toml::table{{"current", h.current}}; }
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

enum CurrentState { paused, playing };

struct MenuGraphical {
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
const RespawnPoint noRespawn = {sf::Vector2f{INFINITY, INFINITY}};

struct Door {
    std::string link;
    bool open;
    sf::Vector2f linkPosition{};
};

struct SoundComponent {
    std::unordered_map<const Action, sf::Sound> sounds;
    SoundComponent(SoundManager &soundManager, const std::unordered_map<const Action, std::string>& sounds)
    {
        for (auto &[action, path] : sounds) {
            this->sounds[action] = sf::Sound();
            this->sounds[action].setBuffer(soundManager.getSoundBuffer(path));
        }
    }
};
