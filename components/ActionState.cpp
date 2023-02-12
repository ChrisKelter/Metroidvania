//
// Created by chris on 22.01.2023.
//

#include "ActionState.h"

void ActionState::addAction(Action action) {
    actions.insert(action);
}
void ActionState::removeAction(Action action) {
    if (isInAction(action)) {
        actions.erase(action);
    }
}

bool ActionState::isInAction(std::vector<Action> action) const {
    auto end = std::remove_if(action.begin(), action.end(), [this](const Action a) {
                    return this->isInAction(a);
                });

    action.erase(end, action.end());
    return action.empty();
}

bool ActionState::isInAction(Action action) const
{
    auto it = actions.find(action);
    return it != actions.end();
}

bool ActionState::hasNoAction() const
{
    return actions.empty();
}
void ActionState::clear() {
    actions.clear();
}
void ActionState::clearAndAddAction(Action action) {
    clear();
    addAction(action);
}
