//
// Created by chris on 22.01.2023.
//

#include "ActionState.h"

void ActionState::addAction(Action action) {
    actions.insert(action);
}
void ActionState::removeAction(Action action) {
    if (inAction(action)) {
        actions.erase(action);
    }
}

bool ActionState::inAction(std::vector<Action> mAction) {
    auto end = std::remove_if(mAction.begin(), mAction.end(), [this](const Action a) {
                    return this->inAction(a);
                });

    mAction.erase(end, mAction.end());
    return mAction.empty();
}

bool ActionState::inAction(Action action)
{
    auto it = actions.find(action);
    return it != actions.end();
}

bool ActionState::noAction()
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
