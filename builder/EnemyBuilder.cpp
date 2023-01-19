//
// Created by Oskar Neuhuber on 29.11.22.
//

#include "EnemyBuilder.h"
#include "../SerializationUtil.h"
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
    auto walkAnimation =
        AnimationTexture{walkTexture, sf::seconds(1),
                         std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};

    auto runAnimation =
        AnimationTexture{walkTexture, sf::seconds(0.7),
                         std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};

    auto idleTexture = textureManager.loadTexture("graphics/enemy_1/Idle.png");
    auto idleAnimation = AnimationTexture{idleTexture, sf::seconds(1),
                                          std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}, {147, 13}}};

    auto attackTexture = textureManager.loadTexture("graphics/enemy_1/Attack.png");
    auto attackAnimation =
        AnimationTexture{attackTexture, sf::seconds(1),
                         std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};

    // TODO: MeleeAttack animation is bigger than the others, looks cut of beacuse of single fixed size
    auto animatedSprite = AnimatedSprite{sf::Vector2i{21, 35}};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.addTexture(Animations::Run, std::move(runAnimation));

    animatedSprite.startAnimation(Animations::Attack);

    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(2, 2);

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

    const std::string instanceId =  std::to_string(enemy); // TODO Load from tilemap

    ecs.addComponent(
        enemy,
        Persistable{instanceId,
                        [this, enemy]() {
                            const float health = ecs.getComponent<Health>(enemy).current;
                            const auto &position = ecs.getComponent<Position>(enemy)->getPosition();
                            return toml::table{{"health", health}, {"position", toml::array{position.x, position.y}}};
                        },
                        [this, enemy](toml::table saveData) {
                            const auto health = SerializationUtil::asFloat(saveData["health"]);
                            const float posX = SerializationUtil::asFloat(saveData["position"][0]);
                            const float posY = SerializationUtil::asFloat(saveData["position"][1]);
                            ecs.getComponent<Health>(enemy).current = health;
                            ecs.getComponent<Position>(enemy)->setPosition(posX, posY);
                        }});
    return enemy;
}
ecs::EntityId EnemyBuilder::buildRanged(ecs::EntityId target, sf::Vector2f position,
                                        const ProjectileBuilder &projectileBuilder)
{
    const ecs::EntityId enemy = ecs.createEntity();
    const auto walkTexture = textureManager.loadTexture("graphics/enemy_ranged/Walk.png");
    auto walkAnimation =
        AnimationTexture{walkTexture, sf::seconds(1),
                         std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};

    auto runAnimation =
        AnimationTexture{walkTexture, sf::seconds(0.7),
                         std::vector<sf::Vector2i>{{4, 13}, {52, 13}, {99, 13}, {147, 13}, {195, 13}, {243, 13}}};

    auto idleTexture = textureManager.loadTexture("graphics/enemy_ranged/Idle.png");
    auto idleAnimation = AnimationTexture{idleTexture, sf::seconds(1),
                                          std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}, {147, 13}}};

    auto attackTexture = textureManager.loadTexture("graphics/enemy_ranged/Attack.png");
    auto attackAnimation =
        AnimationTexture{attackTexture, sf::seconds(1), std::vector<sf::Vector2i>{{3, 13}, {51, 13}, {99, 13}}};

    auto animatedSprite = AnimatedSprite{sf::Vector2i{21, 35}};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.addTexture(Animations::Run, std::move(runAnimation));

    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(2, 2);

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


    const std::string instanceId =  std::to_string(enemy); // TODO Load from tilemap
    // TODO: make more generic and move to a separate class
    ecs.addComponent(
        enemy,
        Persistable{instanceId,
                    [this, enemy]() {
                        const float health = ecs.getComponent<Health>(enemy).current;
                        const auto &position = ecs.getComponent<Position>(enemy)->getPosition();
                        return toml::table{{"health", health}, {"position", toml::array{position.x, position.y}}};
                    },
                    [this, enemy](toml::table saveData) {
                        const auto health = SerializationUtil::asFloat(saveData["health"]);
                        const float posX = SerializationUtil::asFloat(saveData["position"][0]);
                        const float posY = SerializationUtil::asFloat(saveData["position"][1]);
                        ecs.getComponent<Health>(enemy).current = health;
                        ecs.getComponent<Position>(enemy)->setPosition(posX, posY);
                    }});

    return enemy;
}
