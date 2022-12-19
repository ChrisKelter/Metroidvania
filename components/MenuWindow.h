//
// Created by Kristina Magnussen on 09.12.2022
//

#pragma once

#include "../ecs/ECS.h"
#include "../systems/MenuSystem.h"

class MenuWindow : public MenuElement {
  private:
    const ecs::EntityId menu;
    sf::RectangleShape menuWindow;
    /*
    sf::Text button1;
	  sf::Text button2;
    */

  public:
    MenuWindow(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size, const std::shared_ptr<sf::Texture> bgTexture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
};
