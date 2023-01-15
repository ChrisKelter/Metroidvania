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

ecs::EntityId EnemyBuilder::buildMelee(ecs::EntityId target, sf::Vector2f position)
{
    const ecs::EntityId enemy = ecs.createEntity();
    const auto walkTexture = textureManager.loadTexture("graphics/enemy_1/Walk.png");
    /*
    auto walkAnimation =
        AnimationTexture{walkTexture, sf::seconds(1),
                         std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};
    auto runAnimation =
    AnimationTexture{walkTexture, sf::seconds(0.7),
                     std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};
    */
    auto walkTextureRects = std::vector<sf::IntRect>{
        {4,16, 20,32},
        {52,16, 22,33},
        {99,16,25,33},
        {147, 16, 26,32},
        {195, 16,23,33},
        {243, 16, 21,33}
    };
    auto walkAnimation = AnimationTexture{walkTexture, sf::seconds(1), walkTextureRects};
    auto runAnimation = AnimationTexture{walkTexture, sf::seconds(0.7), walkTextureRects};



    auto idleTexture = textureManager.loadTexture("graphics/enemy_1/Idle.png");
    auto idleTextureRects = std::vector<sf::IntRect>{
        {3, 16, 23, 32},
        {51, 16, 23, 32},
        {99, 16, 23, 32},
        {146, 16, 24,32}
    };
    /*auto idleAnimation = AnimationTexture{idleTexture, sf::seconds(1),
                                          std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}, {147, 13}}};*/
    auto idleAnimation = AnimationTexture{idleTexture, sf::seconds(1), idleTextureRects};

    auto attackTexture = textureManager.loadTexture("graphics/enemy_1/Attack.png");
    auto attackTextureRects = std::vector<sf::IntRect>{
        {3, 13,23,32},
        {51, 13,23,32},
        {99, 13,23,32},
        {147, 13,34,32},
        {195, 13,37,32},
        {243, 13,26,32}
    };
   /* auto attackAnimation =
        AnimationTexture{attackTexture, sf::seconds(1),
                         std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};*/
    auto attackAnimation = AnimationTexture{attackTexture, sf::seconds(1), attackTextureRects};


    // TODO: MeleeAttack animation is bigger than the others, looks cut of beacuse of single fixed size
    auto animatedSprite = AnimatedSprite{};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.addTexture(Animations::Run, std::move(runAnimation));

    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(2, 2);
    //define start animation AFTER POSITION AND SCALE
    animatedSprite.startAnimation(Animations::Attack, ecs);

    ecs.addComponent(enemy, StateMachine(new MeleeEnemy::PatrolState(target, enemy)));

    ecs.addComponent(enemy, Position{animatedSprite.shape});
    ecs.addComponent(enemy, Drawable{animatedSprite.shape});
    ecs.addComponent(enemy, Collider{animatedSprite.shape, ColliderType::player});
    ecs.addComponent(enemy, std::move(animatedSprite));
    ecs.addComponent(enemy, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(enemy, Action{Action::none});
    ecs.addComponent(enemy, Physics{80.0f, sf::Vector2f{0, 0}, sf::Vector2f{2000, 2000}, sf::milliseconds(100)});
    ecs.addComponent(enemy, CollisionState{});

    ecs.addComponent(enemy, Patrol{300, 20, sf::seconds(3)});
    ecs.addComponent(enemy, MeleeAttack{10, 5});
    ecs.addComponent(enemy, Chase{80, 500});
    ecs.addComponent(enemy, Health{});
    ecs.addComponent(enemy, RespawnPoint{noRespawn});

    return enemy;
}
ecs::EntityId EnemyBuilder::buildRanged(ecs::EntityId target, sf::Vector2f position,
                                        const ProjectileBuilder &projectileBuilder)
{
    const ecs::EntityId enemy = ecs.createEntity();
    const auto walkTexture = textureManager.loadTexture("graphics/enemy_ranged/Walk.png");
    auto walkTextureRect = std::vector<sf::IntRect>{
        {4, 13, 21, 32},
        {52, 13, 21, 32},
        {99, 13, 21, 32},
        {147, 13, 21, 32},
        {195, 13, 21, 32},
        {243, 13, 21, 32}
    };
    /*auto walkAnimation =
        AnimationTexture{walkTexture, sf::seconds(1),
                         std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};*/

    auto walkAnimation =
        AnimationTexture{walkTexture, sf::seconds(1), walkTextureRect};

    /*auto runAnimation =
        AnimationTexture{walkTexture, sf::seconds(0.7),
                         std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};*/
    auto runAnimation =
        AnimationTexture{walkTexture, sf::seconds(0.7), walkTextureRect};

    auto idleTexture = textureManager.loadTexture("graphics/enemy_ranged/Idle.png");
    auto idleTextureRect = std::vector<sf::IntRect>{
        {3, 13, 21, 32},
        {51, 13, 21, 32},
        {99, 13, 21, 32},
        {147, 13, 21, 32}
    };
    /*auto idleAnimation = AnimationTexture{idleTexture, sf::seconds(1),
                                          std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}, {147, 13}}};*/
    auto idleAnimation = AnimationTexture{idleTexture, sf::seconds(1), idleTextureRect};

    auto attackTexture = textureManager.loadTexture("graphics/enemy_ranged/Attack.png");
    auto attackTextureRect = std::vector<sf::IntRect>{
        {3, 13, 21, 32},
        {51, 13, 21, 32},
        {99, 13, 21, 32}
    };
    /*auto attackAnimation =
        AnimationTexture{attackTexture, sf::seconds(1), std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}}};*/
    auto attackAnimation =
        AnimationTexture{attackTexture, sf::seconds(1), attackTextureRect};

    auto animatedSprite = AnimatedSprite{};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.addTexture(Animations::Run, std::move(runAnimation));


    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(2, 2);
    //define start animation AFTER POSITION AND SCALE
    animatedSprite.startAnimation(Animations::Attack, ecs);


    ecs.addComponent(enemy, StateMachine(new RangedEnemy::PatrolState(target, enemy)));

    ecs.addComponent(enemy, Position{animatedSprite.shape});
    ecs.addComponent(enemy, Drawable{animatedSprite.shape});
    ecs.addComponent(enemy, Collider{animatedSprite.shape, ColliderType::player});
    ecs.addComponent(enemy, std::move(animatedSprite));
    ecs.addComponent(enemy, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(enemy, Action{Action::none});
    ecs.addComponent(enemy, Physics{80.0f, sf::Vector2f{0, 0}, sf::Vector2f{2000, 2000}, sf::milliseconds(100)});
    ecs.addComponent(enemy, CollisionState{});

    ecs.addComponent(enemy, Flee{90, 250});
    ecs.addComponent(enemy, Patrol{600, 5, sf::seconds(3)});

    const BulletGenerator &bulletGenerator =
        BulletGenerator{[&projectileBuilder, enemy](const sf::Vector2f startPosition, const sf::Vector2f targetPosition,
                                                    const RangedAttack attack) {
            return projectileBuilder.buildBullet(startPosition, targetPosition, attack, enemy);
        }};

    ecs.addComponent(enemy, BulletGenerator{bulletGenerator});
    ecs.addComponent(enemy, RangedAttack{512, 25, 400});

    ecs.addComponent(enemy, Health{});
    ecs.addComponent(enemy, RespawnPoint{noRespawn});

    return enemy;
}
