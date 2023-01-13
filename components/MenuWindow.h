//
// Created by Kristina Magnussen on 09.12.2022
//

#pragma once

#include "../ecs/ECS.h"
#include "../systems/MenuSystem.h"
#include "../components/components.h"

class MenuWindow : public MenuElement {
  private:
    const ecs::EntityId menu;
    sf::RectangleShape menuWindow;

  public:
    MenuWindow(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size, const std::shared_ptr<sf::Texture> bgTexture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
}; 

class MenuButton : public MenuElement {
  private:
    const ecs::EntityId menu;
    sf::RectangleShape menuButton;


  public:
    MenuButton(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Texture> bgTexture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
};

class MainMenuWindow : public MenuElement {
  private:
    const ecs::EntityId menu;
    sf::RectangleShape mainMenuWindow;


  public:
    MainMenuWindow(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size, const std::shared_ptr<sf::Texture> bgTexture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
};

class MainMenuButton : public MenuElement {
  private:
    const ecs::EntityId menu;
    sf::RectangleShape mainMenuButton;


  public:
    MainMenuButton(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Texture> bgTexture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;
};