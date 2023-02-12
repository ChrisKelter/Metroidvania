//
// Created by Oskar Neuhuber on 26.10.22.
//

#pragma once

#include "../SerializationUtil.h"
#include "../ecs/ECS.h"
#include "../manager/SoundManager.h"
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

enum class ColliderType { player, ground, ladder, projectile, door, save, chest, heart, shoes, none, item };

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

enum class Action { moveLeft, moveRight, jump, doubleJump, attack, run, interact, spell };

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

struct DoubleJump {
    bool doubleJump = false;
};

template <>
struct serializable<DoubleJump> {
    static std::string key() { return "doubleJump"; }
    static void apply(DoubleJump &doubleJump, const toml::value &value)
    {
        doubleJump.doubleJump = toml::find<bool>(value, "enabled");
    }

    static toml::value create(const DoubleJump &doubleJump) {
        return toml::table{{"enabled", doubleJump.doubleJump}};
    }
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

struct ProjectileGenerator {
    std::function<ecs::EntityId(const sf::Vector2f startPosition, const sf::Vector2f targetPosition,
                                const RangedAttack attack)>
        generate;
};

enum CurrentState { paused, playing, mainMenu, gameWon, playerDead, statsMenu, inventoryMenu };

struct RespawnPoint : sf::Vector2f {};
const RespawnPoint noRespawn = {sf::Vector2f{INFINITY, INFINITY}};

struct Door {
    std::string link;
    bool open;
    sf::Vector2f linkPosition{};
    std::string iid;
};

struct SoundComponent {
    std::unordered_map<const Action, sf::Sound> sounds;
    std::set<Action> started = {}; // keeps track of started sounds, because sound.getStatus doesn't change fast enough
    SoundComponent(SoundManager &soundManager, const std::unordered_map<const Action, std::string>& sounds)
    {
        for (auto &[action, path] : sounds) {
            auto sound = sf::Sound();
            sound.setBuffer(soundManager.getSoundBuffer(path));
            sound.setLoop(true);
            this->sounds[action] = sound;
        }
    }
};

enum WorldmapState { visible, hidden };

struct Submaps {
    std::map<int, std::vector<sf::RectangleShape>> submaps;
    std::vector<int> levels;
    int currentLevel;
};



