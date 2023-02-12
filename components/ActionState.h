//
// Created by chris on 22.01.2023.
//

#ifndef CPP_METROIDVANIA_ACTIONSTATE_H
#define CPP_METROIDVANIA_ACTIONSTATE_H

#include "../ecs/ECS.h"
#include <SFML/Graphics.hpp>
#include <SFML/Graphics/Shape.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/System/Time.hpp>
#include <SFML/System/Vector2.hpp>
#include <cmath>
#include <functional>
#include <iostream>
#include <memory>
#include <utility>
#include <set>
#include "components.h"

class ActionState {
  private:
    std::set<Action> actions;
  public:
    sf::Time interactionDuration = sf::milliseconds(500);
    sf::Time currentInteractionTimer = sf::Time::Zero;
    ActionState() {};
    explicit ActionState(Action action) {actions.insert(action);}
    const std::set<Action>& getActions() const {return actions;}
    void addAction(Action action);
    void removeAction(Action action);
    bool isInAction(Action action) const;
    bool isInAction(std::vector<Action> action) const;
    bool hasNoAction() const;
    void clear();
    void clearAndAddAction(Action action);
};

#endif // CPP_METROIDVANIA_ACTIONSTATE_H
