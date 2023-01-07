//
// Created by Kristina Magnussen on 07.12.2022
//

#include "GameStates.h"


std::unique_ptr<State> PlayState::update(const ecs::ECS &ecs, sf::Time dt) {
    auto &currentGameState = ecs.getComponent<CurrentState>(menu); 
    auto &state = ecs.getComponent<Play>(menu); 
    state.totalTime += dt;
    //std::cout<<"In PlayState" << std::endl; 

    if (currentGameState == CurrentState::paused) {
        return std::make_unique<PauseState>(menu);
    }
    return std::make_unique<PlayState>(*this); 
}

std::unique_ptr<State> PauseState::update(const ecs::ECS &ecs, sf::Time dt) {
    auto &currentGameState = ecs.getComponent<CurrentState>(menu); 
    auto &state = ecs.getComponent<Pause>(menu); 
    state.totalTime += dt;
    //std::cout<<"In PauseState" << std::endl; 

    if (currentGameState == CurrentState::playing) {
        return std::make_unique<PlayState>(menu);
    }
    return std::make_unique<PauseState>(*this); 
}
