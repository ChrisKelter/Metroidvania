//
// Created by Kristina Magnussen on 08.12.2022
//

#include "MenuBuilder.h"
#include "../components/components.h"
#include "../statemachine/GameStates.h"

MenuBuilder::MenuBuilder(ecs::ECS &ecs) : Builder(ecs) 
{
}

ecs::EntityId MenuBuilder::build() {
    const ecs::EntityId menu = ecs.createEntity(); 
    ecs.addComponent(menu, StateMachine(new PlayState(menu)));

    ecs.addComponent(menu, CurrentState{CurrentState::playing}); 
    ecs.addComponent(menu,Pause{});
    ecs.addComponent(menu,Play{}); 

    return menu;
}

