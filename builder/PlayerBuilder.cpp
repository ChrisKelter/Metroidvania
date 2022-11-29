//
// Created by chris on 26.11.2022.
//

#include "PlayerBuilder.h"

PlayerBuilder::PlayerBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), _textureManager(textureManager) { }

unsigned long PlayerBuilder::build(sf::Vector2f position = sf::Vector2f{0,0}, sf::Vector2f scale = sf::Vector2f{1,1})
{
    unsigned long walker = _ecs.createEntity();
    auto walk = _textureManager.loadTexture("Walk.png");
    auto walkAnimation = AnimationTexture{
        walk,
        sf::milliseconds(500),
        std::vector<sf::Vector2i>{{4,13},{52,13},{99,13},{147,13},{195,13},{243,13}}
    };
    auto idle = _textureManager.loadTexture("Idle2.png");
    auto idleAnimation = AnimationTexture{
        idle,
        sf::milliseconds(1000),
        std::vector<sf::Vector2i>{{3,13},{51,13},{99,13},{147,13},{195,13},{243,13}}
    };


    auto animatedSprite = AnimatedSprite{sf::Vector2i{21,35}};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.startAnimation(Animations::Idle);

    //auto animatedSprite = AnimatedSprite(walkTexture, 6, sf::seconds(1.0/8), sf::Vector2i{20,34}, sf::Vector2i{4, 0});

    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(scale.x, scale.y);


    _ecs.addComponent(walker, Position{animatedSprite.shape});
    _ecs.addComponent(walker, Drawable{animatedSprite.shape});
    _ecs.addComponent(walker, std::forward<Collider>(Collider{animatedSprite.shape, ColliderType::player}));
    _ecs.addComponent(walker, std::move(animatedSprite));
    _ecs.addComponent(walker, Velocity{sf::Vector2f(0, 0)});
    _ecs.addComponent(walker, Action{Action::none});
    _ecs.addComponent(walker, Physics{80.0f, sf::Vector2f{0,0}, sf::Vector2f{2000, 2000}, sf::milliseconds(100)});
    _ecs.addComponent(walker, CollisionState{});
    return walker;
}
