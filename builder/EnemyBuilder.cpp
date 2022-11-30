//
// Created by Oskar Neuhuber on 29.11.22.
//

#include "EnemyBuilder.h"
#include "../components/AnimatedSprite.h"
#include "../components/components.h"
#include "../statemachine/EnemyStates.h"

EnemyBuilder::EnemyBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), textureManager(textureManager)
{
}

ecs::EntityId EnemyBuilder::build(ecs::EntityId target, sf::Vector2f position)
{
    const ecs::EntityId enemy = _ecs.createEntity();
    const auto walkTexture = textureManager.loadTexture("graphics/enemy_1/Walk.png");
    auto walkAnimation =
        AnimationTexture{walkTexture, sf::seconds(1),
                         std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};

    auto runAnimation =
        AnimationTexture{walkTexture, sf::seconds(0.7),
                         std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};


    auto idleTexture = textureManager.loadTexture("graphics/enemy_1/Idle.png");
    auto idleAnimation =
        AnimationTexture{idleTexture, sf::seconds(1),
                         std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}, {147, 13}}};

    auto attackTexture = textureManager.loadTexture("graphics/enemy_1/Attack.png");
    auto attackAnimation =
        AnimationTexture{attackTexture, sf::seconds(1),
                         std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};

    // TODO: Attack animation is bigger than the others, looks cut of beacuse of single fixed size
    auto animatedSprite = AnimatedSprite{sf::Vector2i{21, 35}};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.addTexture(Animations::Run, std::move(runAnimation));

    animatedSprite.startAnimation(Animations::Attack);

    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(2, 2);

    _ecs.addComponent(enemy, StateMachine(new PatrolState(target, enemy)));

    _ecs.addComponent(enemy, Position{animatedSprite.shape});
    _ecs.addComponent(enemy, Drawable{animatedSprite.shape});
    _ecs.addComponent(enemy, Collider{animatedSprite.shape, ColliderType::player});
    _ecs.addComponent(enemy, std::move(animatedSprite));
    _ecs.addComponent(enemy, Velocity{sf::Vector2f(0, 0)});
    _ecs.addComponent(enemy, Action{Action::none});
    _ecs.addComponent(enemy, Physics{80.0f, sf::Vector2f{0, 0}, sf::Vector2f{2000, 2000}, sf::milliseconds(100)});
    _ecs.addComponent(enemy, CollisionState{});

    _ecs.addComponent(enemy, Patrol{});
    _ecs.addComponent(enemy, Attack{});
    _ecs.addComponent(enemy, Chase{});
    _ecs.addComponent(enemy, Health{});

    return enemy;
}
