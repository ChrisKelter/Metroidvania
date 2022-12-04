//
// Created by Oskar Neuhuber on 04.12.22.
//

#include "HealthBar.h"


HealthBar::HealthBar(const ecs::EntityId player, const sf::Vector2f &position, const sf::Vector2f &size) : player(player) {
    const auto borderWidth = size.y / 4;
    const auto innerSize = size - sf::Vector2f(borderWidth, borderWidth);
    const auto innerPosition = position + sf::Vector2f(borderWidth, borderWidth);

    background = sf::RectangleShape(innerSize);
    background.setPosition(innerPosition);
    background.setFillColor(sf::Color::Red);
    background.setOutlineColor(sf::Color::White);
    background.setOutlineThickness(borderWidth);

    foreground = sf::RectangleShape(innerSize);
    foreground.setPosition(innerPosition);
    foreground.setFillColor(sf::Color::Green);
}

void HealthBar::update(HudSystem &hudSystem) {
    auto& health = hudSystem.findComponent<Health>(player);

    float healthPercent = std::clamp(health.health / health.maxHealth, 0.f, 1.f);
    foreground.setSize(sf::Vector2f(healthPercent * background.getSize().x, background.getSize().y));
}

void HealthBar::draw(sf::RenderTarget &target, sf::RenderStates states) const {
    target.draw(background, states);
    target.draw(foreground, states);
}
