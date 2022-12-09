//
// Created by Oskar Neuhuber on 26.10.22.
//

#include "ECS.h"
namespace ecs {
EntityId ECS::createEntity()
{
    auto id = nextId++;
    entities[id] = {};
    entitiesVector.push_back(id);
    //std::cout << "Created entity " << id << std::endl;
    return id;
}

void ECS::deleteEntity(EntityId entity)
{
    for (const auto &system : systems) {
        system->removeEntity(entity);
    }

    for (const ComponentType &type : entities.at(entity)) {
        componentSets[type]->erase(entity);
    }

    entities.erase(entity);
    entitiesVector.erase(std::remove(entitiesVector.begin(), entitiesVector.end(), entity), entitiesVector.end());
}

void System::addRequiredComponent(const ComponentType &type, std::shared_ptr<IComponentSet> componentSet)
{
    requiredComponents.insert(type);
    componentSets.insert(std::make_pair(type, std::move(componentSet)));
}

bool System::satisfiesRequirements(const std::unordered_set<ComponentType> &components) const
{
    return std::all_of(
        requiredComponents.begin(), requiredComponents.end(),
        [&components](const ComponentType &componentType) {
            if (auto search = components.find(componentType); search != components.end()) {
                return true;
            }
            return false;
            /* cpp 20: components.contains(componentType);*/
        });
}

void System::addEntity(EntityId entity)
{
    entities.insert(entity);
    fiEntities.push_back(entity);
}

void System::removeEntity(EntityId entity)
{
    entities.erase(entity);
    fiEntities.erase(std::remove(fiEntities.begin(), fiEntities.end(), entity), fiEntities.end());
}

} // namespace ecs
