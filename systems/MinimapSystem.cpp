//
// Created by Kristina Magnussen on 08.01.2023
//

#include "MinimapSystem.h"


void MinimapSystem::render(sf::RenderWindow &window)
{
    auto currentView = window.getView();
    view.reset(sf::FloatRect(0.f, 0.f, 1000, 600));
    view.setViewport(sf::FloatRect(0.57f, 0.05f, 0.4f, 0.4f));
    window.setView(view);

    sf::RenderTexture texture;
    texture.create(1000,600); 

    for (auto entity : entities) {
        // TODO: make each minimap unique, each minimap component gets it's own render texture?
        // Then add a level to each minimap, only display the current level -> for whole map, display all levels
        // Might need an additional discovered bool here 

        // TODO: looks like render texture is not accessible anymore later on 
        const auto &element = getComponent<std::unique_ptr<MinimapElement>>(entity);
 
        texture.draw(*element); 
        texture.display(); 
        sf::Sprite sprite(texture.getTexture());
        sprite.setScale(0.3, 0.3); 
        sprite.setPosition(300, 300); 
        minimapSprites.push_back(sprite);

      
        window.draw(*element);
    }
    window.setView(currentView);

    for (auto sprite : minimapSprites) {
        window.draw(sprite);
        auto position = sprite.getPosition();  
        sprite.setPosition(position.x + 100, position.y); 
    }
}


void MinimapSystem::update(const ecs::ECS &ecs)
{

    for (auto entity : entities) {
        auto &element = getComponent<std::unique_ptr<MinimapElement>>(entity);
        element->update(ecs);
 
    }
}