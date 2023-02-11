//
// Created by Kristina Magnussen on 08.01.2023
//

#include "MinimapSystem.h"


void MinimapSystem::render(sf::RenderWindow &window)
{
    
    sf::RenderTexture texture;
    texture.create(1000,600); 
    sf::Sprite sprite; 
    

    auto currentView = window.getView();
    view.reset(sf::FloatRect(0.f, 0.f, 1000, 600));
    view.setViewport(sf::FloatRect(0.57f, 0.05f, 0.4f, 0.4f));
    window.setView(view);


    for (auto entity : entities) { 
       
        const auto &element = getComponent<std::unique_ptr<MinimapElement>>(entity);    
        window.draw(*element);
        texture.draw(*element); 
    }

    texture.display(); 
    sf::Texture tex = texture.getTexture();
    //textures.insert(std::pair{"bla", sf::Texture{tex}}); 
    sprite.setTexture(tex); 
    sprite.setScale(0.4, 0.4); 
    sprite.setPosition(300, 300); 
    //minimapSprites.push_back(sprite);
    
    //for (auto sprite : minimapSprites) {
    window.draw(sprite);
    auto position = sprite.getPosition();  
    sprite.setPosition(position.x + 100, position.y); 
    //}
    

    window.setView(currentView);
}

void MinimapSystem::update(const ecs::ECS &ecs)
{
    for (auto entity : entities) {
        auto &element = getComponent<std::unique_ptr<MinimapElement>>(entity);
        element->update(ecs);
    }
}
