//
// Created by chris on 26.11.2022.
//

#include "PlayerBuilder.h"
#include "../components/ActionState.h"
#include <SFML/Audio/SoundBuffer.hpp>
#include "../components/Item.h"

PlayerBuilder::PlayerBuilder(ecs::ECS &ecs, TextureManager &textureManager, SoundManager &soundManager) : Builder(ecs), textureManager(textureManager), soundManager(soundManager) { }

ecs::EntityId PlayerBuilder::build(sf::Vector2f position, sf::Vector2f scale= {1,1})
{
    const ecs::EntityId player = ecs.createEntity();
    const auto walk = textureManager.loadTexture("graphics/Walk.png");
    auto walkTextureRect = std::vector<sf::IntRect>{
        {4,13,25,35},
        {52,13,25,35},
        {99,13,25,35},
        {147,13,25,35},
        {195,13,25,35},
        {243,13,25,35}
    };

    auto walkAnimation = AnimationTexture{
        walk,
        sf::milliseconds(500),
        walkTextureRect
    };
    const auto idle = textureManager.loadTexture("graphics/Idle2.png");
    auto idleTextureRect = std::vector<sf::IntRect>{
        {5,14,17,34},
        {53,14,17,34},
        {100,14,18,34},
        {148,14,18,34},
        {197,14,18,34},
        {245,14,17,34}
    };

    auto idleAnimation = AnimationTexture{
        idle,
        sf::milliseconds(1000),
        idleTextureRect
    };

    const auto attack = textureManager.loadTexture("graphics/Walk_attack.png");
    auto attackTextureRect = std::vector<sf::IntRect>{
        {6,13,17,35},
        {55,13,16,35},
        {102,13,24,35},
        {147,13,21,35},
        {198,13,16,35},
        {248,13,13,35}
    };

    auto attackAnimation = AnimationTexture{
        attack,
        sf::milliseconds(1000),
        attackTextureRect
    };

    auto animatedSprite = AnimatedSprite{};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));

    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(scale);
    // start after pos and scale!
    animatedSprite.startAnimation(Animations::Idle, ecs);

    std::shared_ptr<sf::Transformable> cameraTransformable = std::make_shared<sf::Transformable>();
    cameraTransformable->setPosition(position.x, position.y);
    ecs.addComponent(player, CameraPosition{cameraTransformable});

    ecs.addComponent(player, Position{animatedSprite.shape});
    ecs.addComponent(player, Drawable{animatedSprite.shape});
    ecs.addComponent(player, Collider{animatedSprite.shape, ColliderType::player});
    ecs.addComponent(player, std::move(animatedSprite));
    ecs.addComponent(player, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(player, ActionState{});
    ecs.addComponent(player, Physics{40.0f, sf::Vector2f{0, 0}, sf::Vector2f{1000, 1000}, sf::milliseconds(100)});
    ecs.addComponent(player, CollisionState{});
    ecs.addComponent(player, Health{100});
    ecs.addComponent(player, RespawnPoint{position});
    ecs.addComponent(player, MeleeAttack{30, 15});
    ecs.addComponent(player, Inventory{});
    ecs.addComponent(player, DoubleJump{false});

    const std::unordered_map<const Action, std::string> sounds = {
        {Action::jump, "jump.wav"},
        {Action::attack, "punch.wav"},
    };
    ecs.addComponent(player, SoundComponent(soundManager, sounds));

    // only ever one player, so we can use a static string
    ecs.addComponent(player, Persistable::create<Position, Health, CameraPosition, Inventory, DoubleJump>("player", ecs, player));

    return player;
}
