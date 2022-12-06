#include "GameStates.h"


std::unique_ptr<State> PlayState::update(const StateSystem &system, sf::Time dt) {
    auto &state = system.findComponent<Menu>(menu); 
    state.totalTime += dt;
    return std::make_unique<PlayState>(*this); 
}

std::unique_ptr<State> PauseState::update(const StateSystem &system, sf::Time dt) {
    auto &state = system.findComponent<Menu>(menu); 
    state.totalTime += dt;
    return std::make_unique<PauseState>(*this); 
}
