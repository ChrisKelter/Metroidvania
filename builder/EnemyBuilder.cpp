//
// Created by Oskar Neuhuber on 29.11.22.
//

#include "EnemyBuilder.h"
EnemyBuilder::EnemyBuilder(ecs::ECS &ecs, TextureManager &textureManager, SoundManager &soundManager) : Builder(ecs), textureManager(textureManager), soundManager(soundManager)
{
}

ecs::EntityId EnemyBuilder::buildMelee(ecs::EntityId target, const std::string& instanceId, sf::Vector2f position, sf::Vector2f scale = {1,1})
{
    const ecs::EntityId enemy = ecs.createEntity();
    const auto walkTexture = textureManager.loadTexture("graphics/enemy_1/Walk.png");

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

    auto attackAnimation = AnimationTexture{attackTexture, sf::seconds(1), attackTextureRects};


    auto animatedSprite = AnimatedSprite{};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.addTexture(Animations::Run, std::move(runAnimation));

    position.x *= scale.x;
    position.y *= scale.y;
    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(scale);
    //define start animation AFTER POSITION AND SCALE
    animatedSprite.startAnimation(Animations::Attack, ecs);

    ecs.addComponent(enemy, StateMachine(new MeleeEnemy::PatrolState(target, enemy)));

    ecs.addComponent(enemy, Position{animatedSprite.shape});
    ecs.addComponent(enemy, Drawable{animatedSprite.shape});
    ecs.addComponent(enemy, Collider{animatedSprite.shape, ColliderType::player});
    ecs.addComponent(enemy, std::move(animatedSprite));
    ecs.addComponent(enemy, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(enemy, ActionState{});
    ecs.addComponent(enemy, Physics{80.0f, sf::Vector2f{0, 0}, sf::Vector2f{2000, 2000}, sf::milliseconds(100)});
    ecs.addComponent(enemy, CollisionState{});

    ecs.addComponent(enemy, Patrol{300, 20, sf::seconds(3)});
    ecs.addComponent(enemy, MeleeAttack{10, 5});
    ecs.addComponent(enemy, Chase{80, 500});
    ecs.addComponent(enemy, Health{});
    ecs.addComponent(enemy, RespawnPoint{noRespawn});

    const std::unordered_map<const Action, std::string> sounds = {
        {Action::attack, "punch.wav"},
    };
    ecs.addComponent(enemy, SoundComponent(soundManager, sounds));

    ecs.addComponent(enemy, Persistable::create<Health, Position>(instanceId, ecs, enemy));

    return enemy;
}
ecs::EntityId EnemyBuilder::buildRanged(ecs::EntityId target,  const std::string &instanceId, sf::Vector2f position,
                                        const ProjectileBuilder &projectileBuilder, sf::Vector2f scale = {1,1})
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

    auto walkAnimation =
        AnimationTexture{walkTexture, sf::seconds(1), walkTextureRect};

    auto runAnimation =
        AnimationTexture{walkTexture, sf::seconds(0.7), walkTextureRect};

    auto idleTexture = textureManager.loadTexture("graphics/enemy_ranged/Idle.png");
    auto idleTextureRect = std::vector<sf::IntRect>{
        {3, 13, 21, 32},
        {51, 13, 21, 32},
        {99, 13, 21, 32},
        {147, 13, 21, 32}
    };

    auto idleAnimation = AnimationTexture{idleTexture, sf::seconds(1), idleTextureRect};

    auto attackTexture = textureManager.loadTexture("graphics/enemy_ranged/Attack.png");
    auto attackTextureRect = std::vector<sf::IntRect>{
        {3, 13, 21, 32},
        {51, 13, 21, 32},
        {99, 13, 21, 32}
    };

    auto attackAnimation =
        AnimationTexture{attackTexture, sf::seconds(1), attackTextureRect};

    auto animatedSprite = AnimatedSprite{};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.addTexture(Animations::Run, std::move(runAnimation));


    position.x *= scale.x;
    position.y *= scale.y;
    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(scale);
    //define start animation AFTER POSITION AND SCALE
    animatedSprite.startAnimation(Animations::Attack, ecs);


    ecs.addComponent(enemy, StateMachine(new RangedEnemy::PatrolState(target, enemy)));

    ecs.addComponent(enemy, Position{animatedSprite.shape});
    ecs.addComponent(enemy, Drawable{animatedSprite.shape});
    ecs.addComponent(enemy, Collider{animatedSprite.shape, ColliderType::player});
    ecs.addComponent(enemy, std::move(animatedSprite));
    ecs.addComponent(enemy, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(enemy, ActionState{});
    ecs.addComponent(enemy, Physics{80.0f, sf::Vector2f{0, 0}, sf::Vector2f{2000, 2000}, sf::milliseconds(100)});
    ecs.addComponent(enemy, CollisionState{});

    ecs.addComponent(enemy, Flee{90, 250});
    ecs.addComponent(enemy, Patrol{600, 5, sf::seconds(3)});

    const ProjectileGenerator &bulletGenerator = {[&projectileBuilder, enemy](const sf::Vector2f startPosition, const sf::Vector2f targetPosition,
                                                    const RangedAttack attack) {
            return projectileBuilder.buildBullet(startPosition, targetPosition, attack, enemy);
        }};

    ecs.addComponent(enemy, ProjectileGenerator{bulletGenerator});
    ecs.addComponent(enemy, RangedAttack{512, 25, 400});

    ecs.addComponent(enemy, Health{});
    ecs.addComponent(enemy, RespawnPoint{noRespawn});

    const std::unordered_map<const Action, std::string> sounds = {
        {Action::attack, "shoot.wav"},
    };
    ecs.addComponent(enemy, SoundComponent(soundManager, sounds));

    ecs.addComponent(enemy, Persistable::create<Health, Position>(instanceId, ecs, enemy));

    return enemy;
}
ecs::EntityId EnemyBuilder::buildBoss(ecs::EntityId target, const std::string &instanceId, sf::Vector2f position,
                                      const ProjectileBuilder &projectileBuilder, sf::Vector2f scale)
{
    const ecs::EntityId enemy = ecs.createEntity();
    const auto walkTexture = textureManager.loadTexture("graphics/boss_1/Walk.png");

    auto textureHeight = 50;
    auto top = 8;
    auto height = textureHeight - top;

    auto walkTextureRects = std::vector<sf::IntRect>{
        {4,top, 20, height},
        {52,top, 22, height},
        {99,top,25, height},
        {147, top, 26, height},
        {195, top,23, height},
        {243, top, 21, height}
    };
    auto walkAnimation = AnimationTexture{walkTexture, sf::seconds(1), walkTextureRects};
    auto runAnimation = AnimationTexture{walkTexture, sf::seconds(0.7), walkTextureRects};

    auto idleTexture = textureManager.loadTexture("graphics/boss_1/Idle2.png");
    auto idleTextureRects = std::vector<sf::IntRect>{
        {3, 16, 23, 32},
        {51, 16, 23, 32},
        {99, 16, 23, 32},
        {146, 16, 24, 32}
    };

    auto idleAnimation = AnimationTexture{idleTexture, sf::seconds(1), idleTextureRects};

    auto attackTexture = textureManager.loadTexture("graphics/boss_1/Walk_attack.png");

    auto attackTextureRects = std::vector<sf::IntRect>{
        {3, top,23, height},
        {51, top,23, height},
        {99, top,23, height},
        {147, top,38, height},
        {195, top,42, height},
        {243, top,26, height}
    };

    auto attackAnimation = AnimationTexture{attackTexture, sf::seconds(1), attackTextureRects};

    auto spellTexture = textureManager.loadTexture("graphics/boss_1/Angry.png");
    auto spellTextureRects = std::vector<sf::IntRect>{
        {1, top, 27, height},
        {49, top, 27, height},
        {97, top, 27, height},
        {145, top, 27, height},
        {193, top,27, height},
        {241, top,27, height}
    };
    auto spellAnimation = AnimationTexture{spellTexture, sf::seconds(1), spellTextureRects};

    auto animatedSprite = AnimatedSprite{};
    animatedSprite.addTexture(Animations::Walk, std::move(walkAnimation));
    animatedSprite.addTexture(Animations::Idle, std::move(idleAnimation));
    animatedSprite.addTexture(Animations::Attack, std::move(attackAnimation));
    animatedSprite.addTexture(Animations::Run, std::move(runAnimation));
    animatedSprite.addTexture(Animations::Spell, std::move(spellAnimation));

    position.x *= scale.x;
    position.y *= scale.y;
    animatedSprite.shape->setPosition(position);
    animatedSprite.shape->setScale(scale);
    //define start animation AFTER POSITION AND SCALE
    animatedSprite.startAnimation(Animations::Attack, ecs);

    ecs.addComponent(enemy, StateMachine(new BossEnemy::PatrolState(target, enemy)));

    ecs.addComponent(enemy, Position{animatedSprite.shape});
    ecs.addComponent(enemy, Drawable{animatedSprite.shape});
    ecs.addComponent(enemy, Collider{animatedSprite.shape, ColliderType::player});
    ecs.addComponent(enemy, std::move(animatedSprite));
    ecs.addComponent(enemy, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(enemy, ActionState{});
    ecs.addComponent(enemy, Physics{80.0f, sf::Vector2f{0, 0}, sf::Vector2f{2000, 2000}, sf::milliseconds(100)});
    ecs.addComponent(enemy, CollisionState{});

    ecs.addComponent(enemy, Patrol{300, 30, sf::seconds(3)});
    ecs.addComponent(enemy, MeleeAttack{20, 32});
    ecs.addComponent(enemy, Chase{100, 500});

    const ProjectileGenerator &bulletGenerator = {[&projectileBuilder, enemy](const sf::Vector2f startPosition, const sf::Vector2f targetPosition,
                                                                              const RangedAttack attack) {
        return projectileBuilder.buildFireball(startPosition, targetPosition, attack, enemy);
    }};

    ecs.addComponent(enemy, ProjectileGenerator{bulletGenerator});
    ecs.addComponent(enemy, RangedAttack{256, 25, 400});

    ecs.addComponent(enemy, Health{});
    ecs.addComponent(enemy, RespawnPoint{noRespawn});

    ecs.addComponent(enemy, Persistable::create<Health, Position>(instanceId, ecs, enemy));

    return enemy;
}
