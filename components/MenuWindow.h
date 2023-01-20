//
// Created by Kristina Magnussen on 09.12.2022
//

#pragma once

#include "../components/components.h"
#include "../ecs/ECS.h"
#include "../systems/MenuSystem.h"

// TODO: Delete this? 

class MenuWindow : public MenuElement {
  public:
    MenuWindow(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Texture> texture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape menuWindow;
};

class MenuButton : public MenuElement {
  public:
    MenuButton(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Texture> texture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape menuButton;
};

class MainMenuWindow : public MenuElement {
  public:
    MainMenuWindow(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
                   const std::shared_ptr<sf::Texture> texture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape mainMenuWindow;
};

class MainMenuButton : public MenuElement {
  public:
    MainMenuButton(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
                   const std::shared_ptr<sf::Texture> texture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape mainMenuButton;
};

class GameOverElement : public MenuElement {
  public:
    GameOverElement(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
                    const std::shared_ptr<sf::Texture> textureWon, const std::shared_ptr<sf::Texture> textureDied);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape winText;
    sf::RectangleShape deathText;
};

class StatsWindow : public MenuElement {
  public:
    StatsWindow(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Texture> texture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape statsWindow;
};


class StatsButton : public MenuElement {
  public:
    StatsButton(ecs::EntityId menuEntity, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Texture> texture);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    sf::RectangleShape statsButton;
};

class StatsText : public MenuElement {
  public:
    StatsText(ecs::EntityId menuEntity, ecs::EntityId playerEntity, const sf::Vector2f &position, const sf::Vector2f &size,
               const std::shared_ptr<sf::Font> font);
    void draw(sf::RenderTarget &target, sf::RenderStates states) const override;
    void update(const ecs::ECS &ecs) override;

  private:
    const ecs::EntityId menu;
    //const ecs::EntityId player;
    sf::RectangleShape statsText;
};
