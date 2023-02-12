//
// Created by Oskar Neuhuber on 12.11.22.
//

#pragma once
#include <SFML/Graphics/CircleShape.hpp>
#include <SFML/Graphics/Rect.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
// on windows M_PI not found
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace MathUtil {
template <typename T>
T square(T x)
{
    return x * x;
}

template <typename T>
sf::Vector2<T> center(const sf::Rect<T> &rect)
{
    return {rect.left + rect.width / 2, rect.top + rect.height / 2};
}

inline sf::Vector2f center(const sf::CircleShape &circle)
{
    return {circle.getPosition().x + circle.getRadius(), circle.getPosition().y + circle.getRadius()};
}

template <typename T>
T angleDegrees(const sf::Vector2<T> &vector)
{
    return std::atan2(vector.y, vector.x) * 180 / M_PI;
}


template <typename T>
T distance(const sf::Vector2<T> &a, const sf::Vector2<T> &b)
{
    return std::sqrt(square(a.x - b.x) + square(a.y - b.y));
}

template <typename T>
T distance(sf::Rect<T> a, sf::Rect<T> b)
{
    if (a.intersects(b))
        return 0;
    return distance(center(a), center(b));
}

template <typename T>
sf::Vector2<T> normalize(sf::Vector2<T> vector)
{
    auto length = std::sqrt(square(vector.x) + square(vector.y));
    return {vector.x / length, vector.y / length};
}



// https://stackoverflow.com/a/1879223
template <typename T>
bool intersects(const sf::CircleShape &circle, const sf::Rect<T> &rect)
{
    auto circleCenter = center(circle);

    auto closestX = std::clamp(circleCenter.x, rect.left, rect.left + rect.width);
    auto closestY = std::clamp(circleCenter.y, rect.top, rect.top + rect.height);

    auto distanceX = circleCenter.x - closestX;
    auto distanceY = circleCenter.y - closestY;

    auto distanceSquared = square(distanceX) + square(distanceY);
    return distanceSquared < square(circle.getRadius());
}

template <typename T>
bool isInRange(T radius, const sf::Rect<T> &enemyBounds, const sf::Rect<T> &targetBounds)
{
    auto vision = sf::CircleShape(radius);
    vision.setPosition(MathUtil::center(enemyBounds) - sf::Vector2f(radius, radius));

    return MathUtil::intersects(vision, targetBounds);
}

} // namespace MathUtil
