//
// Created by chris on 26.11.2022.
//

#include "PlayerBuilder.h"

PlayerBuilder::PlayerBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), _textureManager(textureManager) { }

unsigned long PlayerBuilder::build()
{
    unsigned long walker = _ecs.createEntity();
    auto walkTexture = _textureManager.loadTexture("Walk.png");

    auto animatedSprite = AnimatedSprite(walkTexture, 6, sf::seconds(1.0/8), sf::Vector2i{20,34}, sf::Vector2i{4, 0});

    animatedSprite.sprite->setPosition(500, 200);
    animatedSprite.sprite->setScale(4, 4);


    _ecs.addComponent(walker, Position{animatedSprite.sprite});
    _ecs.addComponent(walker, Drawable{animatedSprite.sprite});
    _ecs.addComponent(walker, std::forward<Collider>(Collider{animatedSprite.sprite, ColliderType::player}));
    _ecs.addComponent(walker, std::move(animatedSprite));
    _ecs.addComponent(walker, Velocity{sf::Vector2f(0, 0)});
    _ecs.addComponent(walker, Gravity{sf::Vector2f{0,10}});
    _ecs.addComponent(walker, Action{Action::none});
    _ecs.addComponent(walker, Physics{80.0f, sf::Vector2f{0,0}, sf::Vector2f{2000, 2000}, sf::Vector2f{0, 0.2}});
    _ecs.addComponent(walker, CollisionState{});
    return walker;
}
