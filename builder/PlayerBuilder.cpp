//
// Created by chris on 26.11.2022.
//

#include "PlayerBuilder.h"

PlayerBuilder::PlayerBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), textureManager(textureManager) { }

ecs::EntityId PlayerBuilder::build(sf::Vector2f position, sf::Vector2f scale= {1,1})
{
    ecs::EntityId walker = ecs.createEntity();
    auto walk = textureManager.loadTexture("graphics/Walk.png");
    auto walkAnimation = AnimationTexture{
        walk,
        sf::milliseconds(500),
        std::vector<sf::Vector2i>{{4,13},{52,13},{99,13},{147,13},{195,13},{243,13}}
    };
    auto idle = textureManager.loadTexture("graphics/Idle2.png");
    auto idleAnimation = AnimationTexture{
        idle,
        sf::milliseconds(1000),
        std::vector<sf::Vector2i>{{3,13},{51,13},{99,13},{147,13},{195,13},{243,13}}
    };

    auto attack = textureManager.loadTexture("graphics/Walk_attack.png");
    auto attackAnimation = AnimationTexture{
        attack,
        sf::milliseconds(1000),
        std::vector<sf::Vector2i>{{3,13},{51,13},{99,13},{147,13},{195,13},{243,13}}
    };

    auto animatedSprite = AnimatedSprite{sf::Vector2i{21,35}};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.startAnimation(Animations::Idle);

    //auto animatedSprite = AnimatedSprite(walkTexture, 6, sf::seconds(1.0/8), sf::Vector2i{20,34}, sf::Vector2i{4, 0});

    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(scale);


    ecs.addComponent(walker, Position{animatedSprite.shape});
    ecs.addComponent(walker, Drawable{animatedSprite.shape});
    ecs.addComponent(walker, std::forward<Collider>(Collider{animatedSprite.shape, ColliderType::player}));
    ecs.addComponent(walker, std::move(animatedSprite));
    ecs.addComponent(walker, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(walker, Action{Action::none});
    ecs.addComponent(walker, Physics{40.0f, sf::Vector2f{0,0}, sf::Vector2f{1000, 1000}, sf::milliseconds(100)});
    ecs.addComponent(walker, CollisionState{});
    ecs.addComponent(walker, Health{100});
    ecs.addComponent(walker, RespawnPoint{position});
    return walker;
}
