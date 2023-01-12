//
// Created by chris on 26.11.2022.
//

#include "PlayerBuilder.h"

PlayerBuilder::PlayerBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), textureManager(textureManager) { }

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
    // std::vector<sf::Vector2i>{{4,13},{52,13},{99,13},{147,13},{195,13},{243,13}}
    auto walkAnimation = AnimationTexture{
        walk,
        sf::milliseconds(500),
        walkTextureRect
    };
    const auto idle = textureManager.loadTexture("graphics/Idle2.png");
    auto idleTextureRect = std::vector<sf::IntRect>{
        {3,13,25,35},
        {51,13,25,35},
        {99,13,25,35},
        {147,13,25,35},
        {195,13,25,35},
        {243,13,25,35}
    };
    // std::vector<sf::Vector2i>{{3,13},{51,13},{99,13},{147,13},{195,13},{243,13}}
    auto idleAnimation = AnimationTexture{
        idle,
        sf::milliseconds(1000),
        idleTextureRect
    };

    const auto attack = textureManager.loadTexture("graphics/Walk_attack.png");
    auto attackTextureRect = std::vector<sf::IntRect>{
        {3,13,25,35},
        {51,13,25,35},
        {99,13,25,35},
        {147,13,25,35},
        {195,13,25,35},
        {243,13,25,35}
    };
    // std::vector<sf::Vector2i>{{3,13},{51,13},{99,13},{147,13},{195,13},{243,13}}
    auto attackAnimation = AnimationTexture{
        attack,
        sf::milliseconds(1000),
        attackTextureRect
    };

    // TODO: Fix size, as player is bigger while attacking
    auto animatedSprite = AnimatedSprite{sf::Vector2i{25,35}};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.startAnimation(Animations::Idle);

    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(scale);

    ecs.addComponent(player, Position{animatedSprite.shape});
    ecs.addComponent(player, Drawable{animatedSprite.shape});
    ecs.addComponent(player, Collider{animatedSprite.shape, ColliderType::player});
    ecs.addComponent(player, std::move(animatedSprite));
    ecs.addComponent(player, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(player, Action::none);
    ecs.addComponent(player, Physics{40.0f, sf::Vector2f{0,0}, sf::Vector2f{1000, 1000}, sf::milliseconds(100)});
    ecs.addComponent(player, CollisionState{});
    ecs.addComponent(player, Health{100});
    ecs.addComponent(player, RespawnPoint{position});
    ecs.addComponent(player, MeleeAttack{30, 15});
    return player;
}
