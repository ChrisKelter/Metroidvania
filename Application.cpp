//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "Application.h"
Application::Application()
{
    window.create(sf::VideoMode(1280, 720), "Hello SFML!");
    window.setFramerateLimit(90);
    window.setVerticalSyncEnabled(true);
    window.setActive(true);

    sf::Listener::setPosition(window.getView().getCenter().x, window.getView().getCenter().y, 0);

    ecs.registerComponent<Position>();
    ecs.registerComponent<Velocity>();
    ecs.registerComponent<Drawable>();
    ecs.registerComponent<Collider>();
    ecs.registerComponent<AnimatedSprite>();
    ecs.registerComponent<Gravity>();
    ecs.registerComponent<Action>();

    positionSystem = ecs.createSystem<PositionSystem, Position, Velocity, Gravity, Action, Collider>();
    bounceSystem = ecs.createSystem<BounceSystem, Position, Velocity, Collider>();
    spriteSystem = ecs.createSystem<SpriteSystem, AnimatedSprite>();
    bounceSystem->Init();
    bounceSystem->SetBounds(sf::FloatRect(0, 0, (float)window.getSize().x, (float)window.getSize().y));

    renderSystem = ecs.createSystem<RenderSystem, Drawable>();

    inputSystem = ecs.createSystem<InputSystem, Velocity, Gravity, Action>();
    inputSystem->setPositionSystem(positionSystem);
    inputSystem->setBounceSystem(bounceSystem);

    collisionSystem = ecs.createSystem<CollisionSystem, Position, Collider, Gravity, Velocity>();
    //createBall();
    //createFloor();
    createWalker();
    createTilemap();
}


void Application::createTilemap()
{
    tilemap = std::make_shared<Tilemap>();
    Tilemap::path = "../resources/tilemap/"; 

    ldtk::Project project; 
    project.loadFromFile(tilemap->path_to_resources);

    // get world 
    const ldtk::World& world = project.getWorld(); 

    // get level 
    const ldtk::Level& level_0 = world.getLevel(0); 
    std::cout << level_0.name << std::endl;
    
    // load the TileMap
    //Tilemap tilemap(level_0);
    tilemap->load(level_0); 

      // get Entities layer from level_0
    auto& entities_layer = level_0.getLayer("Entities");

    // retrieve collider entities from entities layer and store them in the vector
    
    for (ldtk::Entity& col : entities_layer.getEntitiesByName("Collisions")) {
        tilemap->collisions.emplace_back(
                (float)col.getPosition().x, (float)col.getPosition().y,
                (float)col.getSize().x, (float)col.getSize().y
        );
    }
    
    
    for (auto &layer : level_0.allLayers()) {
        std::string name = layer.getName(); 
        std::cout << name << std::endl; 
    
    } 
    //auto layer = std::make_shared<sf::Drawable>(level_0.getLayer("Wall_shadows")); 

    //auto entity = ecs.createEntity();
    //ecs.addComponent(entity, Drawable{layer}); 

    
}


void Application::createWalker()
{
    unsigned long walker = ecs.createEntity();
    auto animatedSprite = AnimatedSprite("../resources/graphics/Walk.png", 6, sf::seconds(1.0/8), sf::Vector2i{20,34}, sf::Vector2i{4, 0});

    animatedSprite.sprite->setPosition(500, 200);
    animatedSprite.sprite->setScale(4, 4);
    animatedSprite.sprite->setOutlineThickness(0.1);

    ecs.addComponent(walker, Position{animatedSprite.sprite});
    ecs.addComponent(walker, Drawable{animatedSprite.sprite});
    ecs.addComponent(walker, std::forward<Collider>(Collider{animatedSprite.sprite, ColliderType::player}));
    ecs.addComponent(walker, std::move(animatedSprite));
    ecs.addComponent(walker, Velocity{sf::Vector2f(0, 0)});
    ecs.addComponent(walker, Gravity{sf::Vector2f{0,10}});
    ecs.addComponent(walker, Action{Action::none});
}

void Application::createBall()
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> positionXDist(0, window.getSize().x);
    std::uniform_real_distribution<> positionYDist(0, window.getSize().y);
    createBall(sf::Vector2f((float)positionXDist(gen), (float)positionYDist(gen)));
}

void Application::createBall(sf::Vector2f position)
{
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> velocityDist(-100, 100);
    std::uniform_real_distribution<> sizeDist(5, 50);
    std::uniform_int_distribution<> colorDist(0, 255);

    auto entity = ecs.createEntity();

    ecs.addComponent(entity, Velocity{sf::Vector2f{(float)velocityDist(gen), (float)velocityDist(gen)}});
    auto circle = std::make_shared<sf::CircleShape>((float)sizeDist(gen));
    circle->setFillColor(sf::Color(colorDist(gen), colorDist(gen), colorDist(gen)));
    circle->setPosition(position);
    ecs.addComponent(entity, Position{circle});
    ecs.addComponent(entity, std::forward<Drawable>(Drawable{circle}));
    ecs.addComponent(entity, std::forward<Collider>(Collider{circle}));
}
void Application::Run()
{
    // create the camera view
    sf::View view({0, 0, 400, 250});
    view.zoom(0.55f);


    sf::Clock clock;
    while (window.isOpen()) {
        auto dt = clock.restart();
//        std::cout << "FPS " << 1.0f / dt.asSeconds() << std::endl;
        inputSystem->update(window);
        bounceSystem->Update();
        positionSystem->update(dt);
        collisionSystem->update();
        spriteSystem->update(dt); 
        window.clear(); 
        
        // TODO: implement draw function for this?
        tilemap->scaleFactor = std::max(window.getView().getSize().x / 1024, window.getView().getSize().y / 1024)*1.01;
        tilemap->offset = {0, window.getView().getSize().y - 1024 * tilemap->scaleFactor};
        window.draw(tilemap -> getLayer("Wall_shadows")); 
        window.draw(tilemap -> getLayer("Bg_textures"));
        window.draw(tilemap -> getLayer("Collisions")); 
        renderSystem->update(window); 
        
    

        
    }
  
}

void Application::createFloor()
{
    createFloor(sf::Vector2f{50*13, 450});

    for (int i = 0; i < 21; i++) {
        createFloor(sf::Vector2f{50*(float)i, 500});
    }

    for (int i = 17; i < 30; i++) {
        createFloor(sf::Vector2f{50*(float)i, 300});
    }

    for (int i = 0; i < 5; i++) {
        createFloor(sf::Vector2f{50*(float)i, 300});
    }

}

void Application::createFloor(sf::Vector2f position)
{
    auto groundTile = std::make_shared<sf::RectangleShape>(sf::RectangleShape{sf::Vector2f{50,50}});
    groundTile->setPosition(position);

    auto entity = ecs.createEntity();
    ecs.addComponent(entity, Position{groundTile});
    ecs.addComponent(entity, std::forward<Drawable>(Drawable{groundTile}));
    ecs.addComponent(entity, std::forward<Collider>(Collider{groundTile, ColliderType::ground}));
    ecs.addComponent(entity, std::forward<Gravity>(Gravity{sf::Vector2f{0,0}}));
    ecs.addComponent(entity, std::forward<Velocity>(Velocity{sf::Vector2f {0,0}}));
}

