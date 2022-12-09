//
// Created by Kristina Magnussen on 08.12.2022
//

#include "MenuBuilder.h"
#include "../components/components.h"
#include "../statemachine/GameStates.h"

MenuBuilder::MenuBuilder(ecs::ECS &ecs, TextureManager &textureManager) : Builder(ecs), _textureManager(textureManager) 
{
}

ecs::EntityId MenuBuilder::build(sf::Vector2f position, sf::Vector2f scale= {1,1}) {
    
    auto menuScreen = std::make_shared<sf::Sprite>(); 
    auto tx = _textureManager.loadTexture(std::move("graphics/menu_bg.png"));
    menuScreen->setColor(sf::Color(255, 255, 255));
    menuScreen->setTexture(*tx); 
    menuScreen->setPosition(position); 
    menuScreen->setScale(scale);
    
    /*
    auto menuScreen = std::make_shared <sf::RectangleShape>();
    menuScreen->setFillColor(sf::Color(255, 255, 255, 150));
	menuScreen->setSize({ 50.f, 50.f });
    menuScreen->setPosition(220, 330); 
    */
    sf::Font font; 
    if (!font.loadFromFile("../resources/fonts/UbuntuMono-Bold.ttf"))
	{
		std::cerr << "Error loading font" << std::endl;
		return (-1);
	}
    else {
        std::cout << "Font loaded" << std::endl; 
    }


    const ecs::EntityId menu = ecs.createEntity(); 
    ecs.addComponent(menu, StateMachine(new PlayState(menu)));
    ecs.addComponent(menu, CurrentState{CurrentState::playing}); 
    ecs.addComponent(menu, Drawable{Drawable{menuScreen}});
    ecs.addComponent(menu,Pause{});
    ecs.addComponent(menu,Play{}); 

    return menu;
}

